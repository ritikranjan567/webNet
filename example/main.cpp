#include <iostream>
#include <memory>
#include <safeSocket/SafeSocket.h>
#include <dispatch/RequestParser.h>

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
        RequestParser parser;
        constexpr std::size_t maxRequestLen = 1024 * 2;
        char receiveBuffer[maxRequestLen];

        while (true) {
            std::cout << "Listening to 9090:" << std::endl;
            safeSocket->acceptClientSocket();

            int receiveLen = safeSocket->receiveData(receiveBuffer, maxRequestLen);
            parser.parse(receiveBuffer, receiveLen);

            HttpRequest request = parser.request();

            std::cout << request.method << std::endl;
            std::cout << request.url << std::endl;
            std::cout << request.body << std::endl;

            parser.reset();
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
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error during socket setup: " << e.what() << std::endl;
        return 1;
    }

    std::cout << "Thank you have reached the end your program without any issue." << std::endl;
    return 0;
}