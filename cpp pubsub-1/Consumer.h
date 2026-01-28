#pragma once
#include "Queue.h"
#include "MarketTick.h"
#include <atomic>
#include <vector>
#include <chrono>
#include <thread>

class Consumer {
public:
    Consumer(Queue<MarketTick>& queue,
             std::atomic<bool>& running,
             int processing_delay_us)
        : queue_(queue),
          running_(running),
          delay_us_(processing_delay_us) {}

    void run() {
        while (true) {
            MarketTick tick = queue_.dequeue();

            if (!running_) break;

            auto now = std::chrono::steady_clock::now();
            long long latency =
                std::chrono::duration_cast<std::chrono::nanoseconds>(
                    now - tick.publish_ts).count();

            latencies_.push_back(latency);
            processed_++;

            if (delay_us_ > 0) {
                std::this_thread::sleep_for(
                    std::chrono::microseconds(delay_us_));
            }
        }
    }

    size_t processed() const { return processed_; }
    const std::vector<long long>& latencies() const { return latencies_; }

private:
    Queue<MarketTick>& queue_;
    std::atomic<bool>& running_;
    int delay_us_;

    size_t processed_ = 0;
    std::vector<long long> latencies_;
};
