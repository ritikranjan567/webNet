#include <winsock2.h>

class Winsock {
    WSADATA wsaData;
    bool isInitialized{false};
public:
    Winsock();
    Winsock(const Winsock& otherWinsock) = delete;
    Winsock& operator=(const Winsock& otherWinsock) = delete;
    Winsock(Winsock&& otherWinsock) noexcept;
    Winsock& operator=(Winsock&& rhs) noexcept;
    ~Winsock();

public:
    const WSADATA& getwsaData() const noexcept;
    bool IsInitialized() const noexcept;
};