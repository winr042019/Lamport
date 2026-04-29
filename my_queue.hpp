#ifndef MY_QUEUE
#define MY_QUEUE

#include <queue>
#include <mutex>

class MyQueue {
    private:
        std::queue<int> queue_;
        std::mutex mtx;
    public:
        void push(int value);
        bool pop(int& value);
};

#endif