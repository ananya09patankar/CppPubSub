#pragma once
#include "Queue.h"
#include <queue>
#include <mutex>
#include <condition_variable>

template <typename T>
class BlockingQueue : public Queue<T> {
public:
    explicit BlockingQueue(size_t capacity) : capacity_(capacity) {}

    void enqueue(const T& item) override {
        std::unique_lock<std::mutex> lock(mutex_);
        not_full_.wait(lock, [&]() { return queue_.size() < capacity_; });

        queue_.push(item);
        not_empty_.notify_one();
    }

    T dequeue() override {
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_.wait(lock, [&]() { return !queue_.empty(); });

        T item = queue_.front();
        queue_.pop();
        not_full_.notify_one();
        return item;
    }

private:
    std::queue<T> queue_;
    size_t capacity_;

    std::mutex mutex_;
    std::condition_variable not_empty_;
    std::condition_variable not_full_;
};
