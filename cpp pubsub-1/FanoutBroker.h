#pragma once
#include "Queue.h"
#include "MarketTick.h"
#include <vector>

class FanoutBroker {
public:
    explicit FanoutBroker(const std::vector<Queue<MarketTick>*>& queues)
        : queues_(queues) {}

    void publish(const MarketTick& tick) {
        for (auto* q : queues_) {
            q->enqueue(tick);
        }
    }

private:
    std::vector<Queue<MarketTick>*> queues_;
};
