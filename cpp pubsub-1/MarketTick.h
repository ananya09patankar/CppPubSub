#pragma once
#include <string>
#include <chrono>

struct MarketTick {
    std::string symbol;
    double price;
    std::chrono::steady_clock::time_point publish_ts;
};
