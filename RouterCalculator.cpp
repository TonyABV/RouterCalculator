// RouterCalculator.cpp : Defines the entry point for the application.
//

#include "RouterCalculator.h"

using namespace std;

const size_t maxClientsCount = 2;
atomic_bool running = true;
atomic_int serverFd{ -1 };

void handleSignal(int signum)
{
	int savedErrno = errno;

	running = false;

	if (serverFd >= 0)
	{
		shutdown(serverFd, SHUT_RDWR);
	}

	errno = savedErrno;
}

bool registerSinalHandler()
{
	struct sigaction action {};
	action.sa_handler = handleSignal;
	sigemptyset(&action.sa_mask);
	action.sa_flags = 0;

	return sigaction(SIGINT, &action, nullptr) == 0;
}

int main()
{
	// Check that std::atomic_bool do not use mutexis. Prevent dead lock.
	static_assert(atomic_bool::is_always_lock_free);
	static_assert(atomic_int::is_always_lock_free);

	// Listen to SIGINT
	if (!registerSinalHandler())
	{
		cerr << "Can't register SIGINT handler\n";
		return 1;
	}

	Socket server(socket(AF_INET, SOCK_STREAM, 0));

	if (server.get() == -1)
	{
		perror("socket");
		return 1;
	}

	cout << "New socket descriptor: " << server.get() << endl;

	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_port = htons(8080);
	address.sin_addr.s_addr = htonl(INADDR_ANY);

	int opt = 1;
	if (setsockopt(server.get(), SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
	{
		perror("setsockopt");
		return 1;
	}

	if (bind(server.get(), reinterpret_cast<const sockaddr*>(&address), sizeof(address)) == -1)
	{
		perror("bind");
		return 1;
	}

	if (listen(server.get(), 5) == -1)
	{
		perror("listen");
		return 1;
	}

	serverFd = server.get();

	array<Worker, maxClientsCount> workers;

	while (running)
	{
		// Accept connection
		Socket client(accept(server.get(), nullptr, nullptr));
		if (client.get() == -1)
		{
			if (running)
			{
				perror("accept");
			}
			break;
		}

		if (!running) break;

		bool availableThreadFound = false;
		for (auto& worker : workers)
		{
			// Find unoccupied thread
			if (!worker.isActive())
			{
				// Join the finished worker before reusing its slot
				worker.join();
				worker.start(std::move(client));

				availableThreadFound = true;
				break;
			}
		}

		if (!availableThreadFound)
		{
			string message("Clients limit reached\n");
			cout << message;
			Worker::sendAll(client.get(), message);
		}
	}

	// Stop workers
	for (auto& worker : workers)
	{
		worker.stop();
	}
	serverFd = -1;

	cout << "Server stopped successfully\n";
	return 0;
}
