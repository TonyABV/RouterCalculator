// RouterCalculator.cpp : Defines the entry point for the application.
//

#include "RouterCalculator.h"

using namespace std;

const size_t maxClientsCount = 2;

string calculate(const string& expression)
{
	istringstream stream(expression);

	double a, b;
	char op;
	string extra;

	if (!(stream >> a >> op >> b) || (stream >> extra))
		return "Error: invalid expression";

	double result;

	switch (op)
	{
	case '+':
		result = a + b;
		break;
	case '-':
		result = a - b;
		break;
	case '*':
		result = a * b;
		break;
	case '/':
		if (b == 0)
			return "Error: division by zero";
		result = a / b;
		break;
	default:
		return "Error: unknown operator";
	}
	return to_string(result);
}

bool sendAll(int fd, const string& message)
{
	size_t totalSent = 0;

	while (totalSent < message.size())
	{
		ssize_t sent = send(
			fd,
			message.data() + totalSent,
			message.size() - totalSent,
			MSG_NOSIGNAL
		);

		if (sent <= 0)
		{
			if (sent == -1)
				perror("send");

			return false;
		}

		totalSent += sent;
	}

	return true;
}

void handleClient(Socket client)
{
	constexpr size_t maxCommandSize = 4096;

	string pending;
	string buff(4096, '\0');

	while (true)
	{
		// Receive message
		ssize_t receivedSize = recv(client.get(), buff.data(), buff.size(), 0);
		if (receivedSize <= 0)
		{
			if (receivedSize == -1)
				perror("recv");

			return;
		}

		pending.append(buff.data(), receivedSize);

		size_t pos;
		while ((pos = pending.find('\n')) != string::npos)
		{
			if (pos > maxCommandSize)
			{
				sendAll(client.get(), "Error: command too long\n");
				return;
			}

			string expression = pending.substr(0, pos);
			pending.erase(0, pos + 1);

			// Calculate response
			string response = calculate(expression) + "\n";

			// Send response
			if (!sendAll(client.get(), response))
			{
				return;
			}
		}

		if (pending.size() > maxCommandSize)
		{
			sendAll(client.get(), "Error: command too long\n");
			return;
		}
	}
}

int main()
{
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

	array<pair<thread, atomic_bool>, maxClientsCount> threads;

	while (true)
	{
		// Accept connection
		Socket client(accept(server.get(), nullptr, nullptr));
		if (client.get() == -1)
		{
			perror("accept");
			return 1;
		}

		bool availableThreadFound = false;
		for (auto& t : threads)
		{
			// Find unoccupied thread
			if (!t.second)
			{
				if (t.first.joinable())
				{
					// Join the finished worker before reusing its slot
					t.first.join();
				}

				t.second = true;

				t.first = thread([&activityFlag = t.second,
					client = std::move(client)]() mutable
					{
						handleClient(std::move(client));
						activityFlag = false;
					}
				);

				availableThreadFound = true;
				break;
			}
		}

		if (!availableThreadFound)
		{
			string message("Clients limit reached\n");
			cout << message;
			send(client.get(), message.data(), message.size(), MSG_NOSIGNAL);
		}
	}

	return 0;
}
