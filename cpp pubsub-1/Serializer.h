// Serializer.h
#pragma once
#include "MarketTick.h"
#include <cstring>

inline std::string serialize(const MarketTick& tick) {
    std::string buf(sizeof(MarketTick), '\0');
    std::memcpy(buf.data(), &tick, sizeof(MarketTick));
    return buf;
}

inline MarketTick deserialize(const char* data) {
    MarketTick tick;
    std::memcpy(&tick, data, sizeof(MarketTick));
    return tick;
}
