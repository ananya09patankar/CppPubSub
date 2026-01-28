#include "MarketDataPublisher.h"
#include "Consumer.h"
#include "FanoutBroker.h"
#include "RingBufferQueue.h"
#include "OverwriteQueue.h"
#include "BlockingQueue.h"

#include <thread>
#include <atomic>
#include <vector>
#include <iostream>
#include <algorithm>
#include <numeric>

int main() {
    constexpr int runtime_sec = 30;
    std::atomic<bool> running{true};

    RingBufferQueue<MarketTick> trading_queue(1024);
    OverwriteQueue<MarketTick> logging_queue(1024);

    std::vector<Queue<MarketTick>*> queues{
        &trading_queue,
        &logging_queue
    };

    FanoutBroker broker(queues);
    MarketDataPublisher publisher(broker, running);

    Consumer trading(trading_queue, running, 0);      
    Consumer logging(logging_queue, running, 2000);   

    std::thread pub_t(&MarketDataPublisher::run, &publisher);
    std::thread trade_t(&Consumer::run, &trading);
    std::thread log_t(&Consumer::run, &logging);

    std::cout << "Experiment running...\n";
    std::this_thread::sleep_for(std::chrono::seconds(runtime_sec));

    running = false;

    // wake consumers
    trading_queue.enqueue(MarketTick{});
    logging_queue.enqueue(MarketTick{});

    pub_t.join();
    trade_t.join();
    log_t.join();

    std::cout << "Threads joined, printing metrics...\n";

    const auto& lat = trading.latencies();
    if (!lat.empty()) {
        std::vector<long long> sorted = lat;
        std::sort(sorted.begin(), sorted.end());

        long long avg =
            std::accumulate(sorted.begin(), sorted.end(), 0LL) / sorted.size();
        long long p99 = sorted[sorted.size() * 99 / 100];

        double throughput =
            trading.processed() / static_cast<double>(runtime_sec);

        std::cout << "\n=== Trading Metrics ===\n";
        std::cout << "Messages processed: " << trading.processed() << "\n";
        std::cout << "Throughput: " << throughput << " msg/sec\n";
        std::cout << "Avg latency (ns): " << avg << "\n";
        std::cout << "P99 latency (ns): " << p99 << "\n";
    }

    return 0;
}
