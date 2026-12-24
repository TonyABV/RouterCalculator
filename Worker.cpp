#include "Worker.h"

#include <iostream>
#include <sstream>

#include <arpa/inet.h>

using namespace std;

void Worker::start(Socket client)
{
	active = true;
	socket = move(client);
	thread = std::thread([this]()
		{
			handleClient();
			active = false;
		}
	);
}

void Worker::handleClient()
{
	constexpr size_t maxCommandSize = 4096;

	string pending;
	string buff(4096, '\0');

	while (true)
	{
		// Receive message
		ssize_t receivedSize = recv(socket->get(), buff.data(), buff.size(), 0);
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
				sendAll(socket->get(), "Error: command too long\n");
				return;
			}

			string expression = pending.substr(0, pos);
			pending.erase(0, pos + 1);

			// Calculate response
			string response = calculate(expression) + "\n";

			// Send response
			if (!sendAll(socket->get(), response))
			{
				return;
			}
		}

		if (pending.size() > maxCommandSize)
		{
			sendAll(socket->get(), "Error: command too long\n");
			return;
		}
	}
}

void Worker::stop()
{
	if (socket)
	{
		shutdown(socket->get(), SHUT_RDWR);
		join();
	}
}

void Worker::join()
{
	if (thread.joinable())
	{
		thread.join();
	}
	socket.reset();
}

bool Worker::sendAll(int fd, const string& message)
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

string Worker::calculate(const string& expression)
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
