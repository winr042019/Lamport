#include "my_queue.hpp"

#include <queue>
#include <mutex>

void MyQueue::push(int value) {
    std::lock_guard<std::mutex> lock(mtx);
    queue_.push(value);
}

bool MyQueue::pop(int& value) {
    std::lock_guard<std::mutex> lock(mtx);
    if (queue_.empty())
        return false;
    value = queue_.front();
    queue_.pop();
    return true;
}