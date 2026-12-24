#pragma once

#include <unistd.h>

class Socket
{
public:
	explicit Socket(int fd) : fd_(fd) {}

	~Socket()
	{
		if (fd_ != -1)
			close(fd_);
	}

	Socket(const Socket&) = delete;
	Socket& operator=(const Socket&) = delete;

	Socket(Socket&& otherSocket) noexcept : fd_(otherSocket.fd_) { otherSocket.fd_ = -1; }
	Socket& operator=(Socket&& otherSocket) noexcept
	{
		if (this == &otherSocket) return *this;

		if (fd_ != -1)
			close(fd_);

		fd_ = otherSocket.fd_;
		otherSocket.fd_ = -1;
		return *this;
	}

	int get() const
	{
		return fd_;
	}

private:
	int fd_;
};