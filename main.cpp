#include <iostream>
#include <thread>
#include <vector>
#include <random>
#include <chrono>
#include <mutex>
#include <atomic>

#include "my_queue.hpp"
#include "clock.hpp"

#define THREADS 4

int main() {
    std::vector<MyQueue> queues(THREADS);
    std::mutex cout_mtx;
    std::vector<std::thread> threads;
    std::atomic<bool> stop{false};
    for (int i = 0; i < THREADS; i++) {
        std::thread new_thread([i, &queues, &cout_mtx, &stop]() {
            Clock clock;
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<int> dist(-1, THREADS-1);
            while (!stop.load()) {
                int id;
                int received_time;
                while (queues[i].pop(received_time)) {
                    {
                        std::lock_guard<std::mutex> lock(cout_mtx);
                        std::cout << "Thread " << i << " got a message with time " << received_time << std::endl;
                    }
                    if (received_time > clock.getTime()) {
                        clock.setTime(received_time);
                    }
                    clock.increaseTime();
                } do {
                    id = dist(gen);
                } while (id == i);

                if (id == -1) {
                    clock.increaseTime();
                    {
                        std::lock_guard<std::mutex> lock(cout_mtx);
                        std::cout << "Thread " << i << " performs an action" << std::endl;
                    }
                } else if (id >= 0) {
                    clock.increaseTime();
                    queues[id].push(clock.getTime());
                    {
                        std::lock_guard<std::mutex> lock(cout_mtx);
                        std::cout << "Thread " << i << " sends to thread " << id << std::endl;
                    }
                }
                {
                    std::lock_guard<std::mutex> lock(cout_mtx);
                    std::cout << "\tThread " << i << " has its clock at " << clock.getTime() << std::endl;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
            }
        });
        threads.push_back(std::move(new_thread));
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(5000));
    stop.store(true);
    for (int i = 0; i < THREADS; i++) {
        threads[i].join();
    }
    return 0;
}
