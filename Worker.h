#pragma once

#include <atomic>
#include <optional>
#include <string>
#include <thread>

#include "Socket.h"

class Worker
{
public:


	void start(Socket client);
	void handleClient();
	void stop();
	void join();

	static bool sendAll(int fd, const std::string& message);
	static std::string calculate(const std::string& expression);

	bool isActive() { return active; }
private:
	std::thread thread;
	std::atomic_bool active{ false };
	std::optional<Socket> socket;
};