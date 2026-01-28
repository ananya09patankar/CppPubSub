#pragma once
#include "Queue.h"
#include <vector>
#include <mutex>
#include <condition_variable>

/*
 * OverwriteQueue:
 * - Bounded
 * - NEVER blocks producer
 * - Drops oldest element when full
 * - Consumer blocks only when empty
 *
 * Intended for low-priority paths (e.g., logging)
 */
template <typename T>
class OverwriteQueue : public Queue<T> {
public:
    explicit OverwriteQueue(size_t capacity)
        : buffer_(capacity), capacity_(capacity) {}

    // Producer never blocks
    void enqueue(const T& item) override {
        std::lock_guard<std::mutex> lock(mutex_);

        if (size_ == capacity_) {
            // Drop oldest
            head_ = (head_ + 1) % capacity_;
            size_--;
            dropped_++;
        }

        buffer_[tail_] = item;
        tail_ = (tail_ + 1) % capacity_;
        size_++;

        not_empty_.notify_one();
    }

    // Consumer blocks only if empty
    T dequeue() override {
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_.wait(lock, [&] { return size_ > 0; });

        T item = buffer_[head_];
        head_ = (head_ + 1) % capacity_;
        size_--;

        return item;
    }

    size_t dropped() const {
        return dropped_;
    }

private:
    std::vector<T> buffer_;
    size_t capacity_;

    size_t head_ = 0;
    size_t tail_ = 0;
    size_t size_ = 0;
    size_t dropped_ = 0;

    std::mutex mutex_;
    std::condition_variable not_empty_;
};
