#pragma once

#include "FanoutBroker.h"
#include "MarketTick.h"
#include "Serializer.h"   // for deserialize()

#include <atomic>
#include <iostream>  
#include <chrono>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

class MarketDataPublisher {
public:
    MarketDataPublisher(FanoutBroker& broker,
                        std::atomic<bool>& running)
        : broker_(broker), running_(running) {}

    void run() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 1);
    std::cout << "Waiting for TCP connection...\n";
    std::cout.flush();


    int client_fd = accept(server_fd, nullptr, nullptr);

    char buffer[sizeof(MarketTick)];

    while (running_) {
        ssize_t n = recv(client_fd, buffer, sizeof(buffer), 0);
        if (n == sizeof(MarketTick)) {
            MarketTick tick = deserialize(buffer);
            broker_.publish(tick);
        }
    }
}

private:
    FanoutBroker& broker_;
    std::atomic<bool>& running_;
};
