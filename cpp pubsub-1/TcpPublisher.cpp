// TcpPublisher.cpp
#include "MarketTick.h"
#include "Serializer.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include <iostream>
#include <chrono>

int main() {
    std::cout << "TCP Publisher starting...\n";

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    std::cout << "Connected to server\n";

    while (true) {
        MarketTick tick{"AAPL", 100.0, std::chrono::steady_clock::now()};
        auto bytes = serialize(tick);

        ssize_t sent = send(sock, bytes.data(), bytes.size(), 0);
        if (sent < 0) {
            perror("send");
            break;
        }
    }

    close(sock);
    return 0;
}
