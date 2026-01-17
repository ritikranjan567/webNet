#include "safeSocket/WinSafeSocket.h"
#include<utility>
#include<system_error>

WinSafeSocket::WinSafeSocket(WinSafeSocket&& other) noexcept
	: wsaData(std::move(other.wsaData)), hints(std::move(other.hints)), result(std::exchange(other.result, nullptr)),
	lisSocket(std::exchange(other.lisSocket, INVALID_SOCKET)), clientSocket(std::exchange(other.clientSocket, INVALID_SOCKET)),
	mPort(std::exchange(other.mPort, nullptr)), iResult(other.iResult)
{
}

WinSafeSocket& WinSafeSocket::operator=(WinSafeSocket&& rhs) noexcept
{
	if (&rhs == this) return *this;

	wsaData = std::move(rhs.wsaData);
	hints = std::move(rhs.hints);
	result = std::exchange(rhs.result, nullptr);
	lisSocket = std::exchange(rhs.lisSocket, INVALID_SOCKET);
	clientSocket = std::exchange(rhs.clientSocket, INVALID_SOCKET);
	mPort = std::exchange(rhs.mPort, nullptr);
	iResult = rhs.iResult;

	return *this;
}

WinSafeSocket::~WinSafeSocket() {
	if (result != nullptr) freeaddrinfo(result);
	closeListenSocket();
	closeClientSocket();
	WSACleanup();
}

void WinSafeSocket::init(Type type, const char* port)
{
	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult != 0) {
		throw std::system_error(iResult, std::system_category(), "Unable to initialized WSA");
	}
	hints.ai_family = AF_INET;
	hints.ai_flags = AI_PASSIVE;

	switch (type)
	{
	case SafeSocket::TCP:
		hints.ai_socktype = SOCK_STREAM;
		hints.ai_protocol = IPPROTO_TCP;
		break;
	case SafeSocket::UDP:
		hints.ai_socktype = SOCK_DGRAM;
		hints.ai_protocol = IPPROTO_UDP;
		break;
	default:
		throw std::runtime_error("Unsupport socket type by the library");
	}
	mPort = port;
}

void WinSafeSocket::setupSocket()
{
	resolveAddrInfo();
	createSocket();
	bindSocket();
	listenSocket();
}

int WinSafeSocket::receiveData(char* buffer, int buffLen, int flags)
{
	iResult = recv(clientSocket, buffer, buffLen, flags);
	if (iResult < 0) throw std::system_error(WSAGetLastError(), std::system_category(), "socket failed to receive data");

	return iResult;
}

int WinSafeSocket::sendData(const char* buffer, int buffLen, int flags)
{
	iResult = send(clientSocket, buffer, buffLen, flags);
	return iResult;
}

void WinSafeSocket::resolveAddrInfo()
{
	iResult = getaddrinfo(NULL, mPort, &hints, &result);
	if (iResult != 0) {
		throw std::system_error(iResult, std::system_category(), "Unable to resolve the address and port");
	}
}

void WinSafeSocket::createSocket()
{
	lisSocket = socket(hints.ai_family, hints.ai_socktype, hints.ai_protocol);
	if (lisSocket == INVALID_SOCKET) {
		throw std::system_error(WSAGetLastError(), std::system_category(), "socket creating failed");
	}
}

void WinSafeSocket::bindSocket()
{
	iResult = bind(lisSocket, result->ai_addr, (int)result->ai_addrlen);
	if (iResult == SOCKET_ERROR) {
		throw std::system_error(WSAGetLastError(), std::system_category(), "Unable to bind the socket");
	}
	freeaddrinfo(result);
	result = nullptr;
}

void WinSafeSocket::listenSocket()
{
	iResult = listen(lisSocket, SOMAXCONN);
	if (iResult == SOCKET_ERROR) {
		throw std::system_error(WSAGetLastError(), std::system_category(), "Socket unable to listen due to some error");
	}
}

void WinSafeSocket::acceptClientSocket()
{
	if (clientSocket != INVALID_SOCKET)
		throw std::runtime_error("Client socket already initialized");
	clientSocket = accept(lisSocket, NULL, NULL);
	if (clientSocket == INVALID_SOCKET) {
		throw std::system_error(WSAGetLastError(), std::system_category(), "Socket accept failed");
	}
}

void WinSafeSocket::closeListenSocket()
{
	if (lisSocket == INVALID_SOCKET) return;
	closesocket(lisSocket);
	lisSocket = INVALID_SOCKET;
}

void WinSafeSocket::closeClientSocket() 
{
	if (clientSocket == INVALID_SOCKET) return;
	closesocket(clientSocket);
	clientSocket = INVALID_SOCKET;
}

void WinSafeSocket::shutdownClientSocket() {
	iResult = shutdown(clientSocket, SD_SEND);
	closeClientSocket();
	if (iResult == SOCKET_ERROR) {
		throw std::system_error(WSAGetLastError(), std::system_category(), "Unable to shutdown current client socket");
	}
}


