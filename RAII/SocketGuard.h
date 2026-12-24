#ifndef SOCKETGUARD_H_
#define SOCKETGUARD_H_

#include <winsock2.h>

class SocketGuard
{
private:
	SOCKET _socket = INVALID_SOCKET;

public:
	explicit SocketGuard(SOCKET socket);
	~SocketGuard();

	SocketGuard(const SocketGuard& other) = delete;
	SocketGuard& operator=(const SocketGuard& other) = delete;

	SocketGuard(SocketGuard&& other) noexcept;
	SocketGuard& operator=(SocketGuard&& other) noexcept;

	SOCKET Get() const noexcept { return _socket; }
	bool IsValid() const noexcept { return _socket != INVALID_SOCKET; }
};

#endif // !SOCKETGUARD_H_