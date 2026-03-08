// ── Platform detection ────────────────────────────────────────────
#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef SOCKET SocketType;
    #define INVALID_SOCK INVALID_SOCKET
    #define CLOSE_SOCKET closesocket
    #define SOCK_ERROR   SOCKET_ERROR
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    typedef int SocketType;
    #define INVALID_SOCK -1
    #define CLOSE_SOCKET close
    #define SOCK_ERROR   -1
#endif

#include <iostream>
#include <string>
#include <atomic>
#include "http_parser.h"
#include "response.h"
#include "threadpool.h"
#include "logger.h"
#include "config.h"
#include "file_handler.h"

const int BUFFER_SIZE = 8192;
std::atomic<int> totalRequests{0};

void handleClient(SocketType clientSocket) {
    char buffer[BUFFER_SIZE] = {};
    int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);

    if (bytesReceived > 0) {
        std::string rawRequest(buffer, bytesReceived);
        HttpRequest req      = parseRequest(rawRequest);
        std::string response = buildResponse(req);
        send(clientSocket, response.c_str(), (int)response.size(), 0);

        int count = ++totalRequests;
        LOG_INFO("Request #" + std::to_string(count)
                 + " " + req.method + " " + req.path);
    }

    CLOSE_SOCKET(clientSocket);
}

int main() {
        // Disable console output in Release for max performance
    #ifdef NDEBUG
        Logger::instance().setLevel(LogLevel::NONE);
    #else
        Logger::instance().setLevel(LogLevel::INFO);
    #endif

        std::cout << "══════════════════════════════\n";
        std::cout << "   C++ HTTP Server v1.0\n";
        std::cout << "══════════════════════════════\n\n";
        Config cfg = Config::load("../config.txt");
        cfg.print();
        std::cout << "\n";

//  Winsock init (Windows only) 
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        LOG_ERROR("WSAStartup failed");
        return 1;
    }
#endif

    // Create socket 
    SocketType serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCK) {
        LOG_ERROR("socket() failed");
        return 1;
    }

    // Allow port reuse 
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR,
               (char*)&opt, sizeof(opt));

    // Bind 
    sockaddr_in serverAddr{};
    serverAddr.sin_family      = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port        = htons(cfg.port);

    if (bind(serverSocket, (sockaddr*)&serverAddr,
             sizeof(serverAddr)) == SOCK_ERROR) {
        LOG_ERROR("bind() failed");
        CLOSE_SOCKET(serverSocket);
        return 1;
    }

    listen(serverSocket, SOMAXCONN);

    // Start thread pool 
    preloadFiles(cfg.wwwRoot);
    ThreadPool pool(cfg.threads);

    LOG_INFO("Server running on http://localhost:"
             + std::to_string(cfg.port));
    LOG_INFO("Thread pool size: "
             + std::to_string(cfg.threads));
    std::cout << "\n";

    // Accept loop
    while (true) {
        sockaddr_in clientAddr{};
        #ifdef _WIN32
            int clientSize = sizeof(clientAddr);
        #else
            socklen_t clientSize = sizeof(clientAddr);
        #endif
        SocketType clientSocket = accept(serverSocket,
                                         (sockaddr*)&clientAddr,
                                         &clientSize);
        if (clientSocket == INVALID_SOCK) continue;

        pool.enqueue([clientSocket]() {
            handleClient(clientSocket);
        });
    }

    CLOSE_SOCKET(serverSocket);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}