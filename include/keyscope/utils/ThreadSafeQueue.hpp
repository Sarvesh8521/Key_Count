#pragma once

#include <condition_variable>
#include <chrono>
#include <mutex>
#include <optional>
#include <queue>
#include <utility>
#include <vector>

namespace keyscope::utils {

template <typename T>
class ThreadSafeQueue {
public:
    ThreadSafeQueue() = default;

    ThreadSafeQueue(const ThreadSafeQueue&) = delete;
    ThreadSafeQueue& operator=(const ThreadSafeQueue&) = delete;

    void push(T value)
    {
        {
            std::lock_guard lock(mutex_);
            if (closed_) {
                return;
            }
            queue_.push(std::move(value));
        }
        cv_.notify_one();
    }

    [[nodiscard]] std::optional<T> waitPop()
    {
        std::unique_lock lock(mutex_);
        cv_.wait(lock, [this] { return closed_ || !queue_.empty(); });
        if (queue_.empty()) {
            return std::nullopt;
        }

        auto value = std::move(queue_.front());
        queue_.pop();
        return value;
    }

    template <typename Rep, typename Period>
    [[nodiscard]] std::optional<T> waitPopFor(const std::chrono::duration<Rep, Period>& timeout)
    {
        std::unique_lock lock(mutex_);
        cv_.wait_for(lock, timeout, [this] { return closed_ || !queue_.empty(); });
        if (queue_.empty()) {
            return std::nullopt;
        }

        auto value = std::move(queue_.front());
        queue_.pop();
        return value;
    }

    [[nodiscard]] std::vector<T> drain(std::size_t maxItems)
    {
        std::vector<T> values;
        std::lock_guard lock(mutex_);
        while (!queue_.empty() && values.size() < maxItems) {
            values.push_back(std::move(queue_.front()));
            queue_.pop();
        }
        return values;
    }

    void close()
    {
        {
            std::lock_guard lock(mutex_);
            closed_ = true;
        }
        cv_.notify_all();
    }

    [[nodiscard]] bool closed() const
    {
        std::lock_guard lock(mutex_);
        return closed_;
    }

private:
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    std::queue<T> queue_;
    bool closed_ = false;
};

} // namespace keyscope::utils
