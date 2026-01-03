#include <winsock/Winsock.h>
#include <system_error>
#include <utility>

Winsock::Winsock() {
    const int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        throw std::system_error(iResult, std::system_category(), "WSAStartup failed");
    }
    isInitialized = true;
}

Winsock::Winsock(Winsock&& otherSock) noexcept : 
    wsaData(otherSock.wsaData),
    isInitialized(std::exchange(otherSock.isInitialized, false)) {}
Winsock& Winsock::operator=(Winsock&& rhs) noexcept {
    if (&rhs == this) return *this;
    wsaData = rhs.wsaData;
    isInitialized = std::exchange(rhs.isInitialized, false);
    return *this;
}
Winsock::~Winsock() {
    if (isInitialized) {
        std::ignore = WSACleanup();
        isInitialized = false;
    }
}
const WSADATA& Winsock::getwsaData() const noexcept {
    return wsaData;
}
bool Winsock::IsInitialized() const noexcept {
    return isInitialized;
}