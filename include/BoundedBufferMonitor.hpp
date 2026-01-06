#pragma once

#include <condition_variable>
#include <cstddef>
#include <deque>
#include <mutex>
#include <optional>
#include <utility>

// A classic Monitor-style bounded buffer:
// - All shared state is private
// - Public methods are the monitor procedures
// - A single mutex provides mutual exclusion
// - Condition variables provide waiting on state predicates

template <typename T>
class BoundedBufferMonitor {
public:
    explicit BoundedBufferMonitor(std::size_t capacity)
        : capacity_(capacity) {}

    // Put an item into the buffer, blocking while the buffer is full.
    void put(T item) {
        std::unique_lock<std::mutex> lk(m_);
        not_full_.wait(lk, [&] { return q_.size() < capacity_; });

        q_.push_back(std::move(item));

        // Wake one consumer
        not_empty_.notify_one();
    }

    // Get an item from the buffer, blocking while the buffer is empty.
    T get() {
        std::unique_lock<std::mutex> lk(m_);
        not_empty_.wait(lk, [&] { return !q_.empty(); });

        T item = std::move(q_.front());
        q_.pop_front();

        // Wake one producer
        not_full_.notify_one();
        return item;
    }

    // Non-blocking attempt to get an item.
    std::optional<T> try_get() {
        std::lock_guard<std::mutex> lk(m_);
        if (q_.empty()) return std::nullopt;

        T item = std::move(q_.front());
        q_.pop_front();

        not_full_.notify_one();
        return item;
    }

    std::size_t size() const {
        std::lock_guard<std::mutex> lk(m_);
        return q_.size();
    }

    std::size_t capacity() const noexcept { return capacity_; }

private:
    mutable std::mutex m_;
    std::condition_variable not_full_;
    std::condition_variable not_empty_;

    std::deque<T> q_;
    std::size_t capacity_;
};
