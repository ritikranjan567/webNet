#include <iostream>
#include <memory>
#include<safeSocket/SafeSocket.h>

#ifdef _WIN32
    #include<safeSocket/WinSafeSocket.h>
#endif // _WIN32



int main() {
    std::unique_ptr<SafeSocket> safeSocket;

#ifdef _WIN32
    safeSocket = std::make_unique<WinSafeSocket>();
    std::cout << "we are using windows implementation" << std::endl;
#endif // _WIN32

    try {
        safeSocket->init(SafeSocket::TCP, "9090");
        safeSocket->setupSocket();
        std::cout << "Listening to 9090:" << std::endl;
        safeSocket->acceptClientSocket();
        char buffer[1024];
        safeSocket->receiveData(buffer);
        std::cout << "Request data: " << buffer << std::endl;
        const char* httpResponse =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: 12\r\n"
            "Connection: close\r\n"
            "\r\n"
            "Hello world!";
        safeSocket->sendData(httpResponse, (int)strlen(httpResponse));
        safeSocket->shutdownClientSocket();
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error during socket setup: " << e.what() << std::endl;
        return 1;
    }

    std::cout << "Thank you have reached the end your program without any issue." << std::endl;
    return 0;
}