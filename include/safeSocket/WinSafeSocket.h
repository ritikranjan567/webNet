#include <winsock2.h>
#include<ws2tcpip.h>

#include <safeSocket/SafeSocket.h>
#pragma once

class WinSafeSocket : public SafeSocket {
	WSADATA wsaData{};
	addrinfo hints{};
	addrinfo* result = nullptr;
	SOCKET lisSocket = INVALID_SOCKET;
	SOCKET clientSocket = INVALID_SOCKET;
	const char* mPort = nullptr;
	int iResult = -1;

protected:
	void resolveAddrInfo() override;
	void createSocket() override;
	void bindSocket() override;
	void listenSocket() override;
	void closeListenSocket() override;
	void closeClientSocket() override;

public:
	WinSafeSocket() = default;
	WinSafeSocket(const WinSafeSocket& other) = delete;
	WinSafeSocket& operator=(const WinSafeSocket& rhs) = delete;
	WinSafeSocket(WinSafeSocket&& other) noexcept;
	WinSafeSocket& operator=(WinSafeSocket&& rhs) noexcept;
	~WinSafeSocket();

public:
	void init(Type type, const char* port) override;
	void setupSocket() override;
	void acceptClientSocket() override;
	void shutdownClientSocket() override;
	int receiveData(char* buffer, int buffLen = DEFAULT_BUFLEN, int flags = 0) override;
	int sendData(const char* buffer, int buffLen = DEFAULT_SEND_BUFLEN, int flags = 0) override;
};