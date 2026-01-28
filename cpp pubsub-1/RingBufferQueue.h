#pragma once
#include "Queue.h"
#include <vector>
#include <mutex>
#include <condition_variable>

template <typename T>
class RingBufferQueue : public Queue<T> {
public:
    explicit RingBufferQueue(size_t capacity)
        : buffer_(capacity), capacity_(capacity) {}

    void enqueue(const T& item) override {
        std::unique_lock<std::mutex> lock(mutex_);
        not_full_.wait(lock, [&] { return size_ < capacity_; });

        buffer_[tail_] = item;
        tail_ = (tail_ + 1) % capacity_;
        size_++;

        not_empty_.notify_one();
    }

    T dequeue() override {
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_.wait(lock, [&] { return size_ > 0; });

        T item = buffer_[head_];
        head_ = (head_ + 1) % capacity_;
        size_--;

        not_full_.notify_one();
        return item;
    }

private:
    std::vector<T> buffer_;
    size_t capacity_;
    size_t head_ = 0, tail_ = 0, size_ = 0;

    std::mutex mutex_;
    std::condition_variable not_empty_, not_full_;
};
