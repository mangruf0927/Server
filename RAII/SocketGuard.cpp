#include "SocketGuard.h"

SocketGuard::SocketGuard(SOCKET socket)
	: _socket(socket)
{
	
}

SocketGuard::~SocketGuard()
{
	if (IsValid())
	{
		::closesocket(_socket);
	}
}

SocketGuard::SocketGuard(SocketGuard&& other) noexcept
	: _socket(other._socket)
{
	other._socket = INVALID_SOCKET;
}

SocketGuard& SocketGuard::operator=(SocketGuard&& other) noexcept
{
	if (this != &other)
	{
		if (IsValid())
		{
			::closesocket(_socket);
		}

		_socket = other._socket;
		other._socket = INVALID_SOCKET;
	}

	return *this;
}
