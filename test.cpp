#include <iostream>
#include <thread>
#include <vector>
#include <random>
#include <queue>
#include <chrono>
#include <mutex>
#include <atomic>

#include "my_queue.hpp"
#include "clock.hpp"

#define THREADS 2

int main() {
    std::vector<MyQueue> queues(THREADS);
    std::mutex cout_mtx;
    std::vector<std::thread> threads;
    std::atomic<bool> stop{false};
    std::atomic<int> thread_choice{-1};
    std::atomic<int> action_choice{-2};
    for (int i = 0; i < THREADS; i++) {
        std::thread new_thread([i, &queues, &cout_mtx, &stop, &thread_choice, &action_choice]() {
            Clock clock;
            while (!stop.load()) {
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
                }

                if (thread_choice == i) {
                    if (action_choice == -1) {
                        clock.increaseTime();
                        {
                            std::lock_guard<std::mutex> lock(cout_mtx);
                            std::cout << "Thread " << i << " performs an action" << std::endl;
                        }
                    } else {
                        clock.increaseTime();
                        queues[action_choice].push(clock.getTime());
                        {
                            std::lock_guard<std::mutex> lock(cout_mtx);
                            std::cout << "Thread " << i << " sends to thread " << action_choice << std::endl;
                        }
                    }
                }
                {
                    std::lock_guard<std::mutex> lock(cout_mtx);
                    std::cout << "\tThread " << i << " has its clock at " << clock.getTime() << std::endl;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
            }
        });
        threads.push_back(std::move(new_thread));
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    thread_choice.store(1);
    action_choice.store(0);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    thread_choice.store(0);
    action_choice.store(-1);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    thread_choice.store(1);
    action_choice.store(-1);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    stop.store(true);
    for (int i = 0; i < THREADS; i++) {
        threads[i].join();
    }
    return 0;
}
