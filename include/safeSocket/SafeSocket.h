#include <utility>

#ifndef DEFAULT_BUFLEN
#define DEFAULT_BUFLEN 1024
#endif // !DEFAULT_BUFLEN

#ifndef DEFAULT_SEND_BUFLEN
#define DEFAULT_SEND_BUFLEN 1024
#endif // !DEFAULT_SEND_BUFLEN

#pragma once



class SafeSocket {
public:
	enum Type
	{
		TCP, UDP
	};
protected:
	virtual void resolveAddrInfo() = 0;
	virtual void createSocket() = 0;
	virtual void bindSocket() = 0;
	virtual void listenSocket() = 0;
	virtual void closeListenSocket() = 0;
	virtual void closeClientSocket() = 0;
public:
	virtual ~SafeSocket() = default;
	virtual void init(Type type, const char* port) = 0;
	virtual void setupSocket() = 0;
	virtual void acceptClientSocket() = 0;
	virtual void shutdownClientSocket() = 0;
	virtual int receiveData(char* buffer, int buffLen = DEFAULT_BUFLEN, int flags = 0) = 0;
	virtual int sendData(const char* buffer, int buffLen = DEFAULT_SEND_BUFLEN, int flags = 0) = 0;
};