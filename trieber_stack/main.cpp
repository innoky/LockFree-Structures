#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <chrono>
#include <cassert>

#include "LFStack.h"

int main() {
    LockFreeStack<int> stack;

    constexpr int num_threads = 8;
    constexpr int ops_per_thread = 100000;

    std::atomic<int> push_count{0};
    std::atomic<int> pop_count{0};

    auto start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;

    for (int t = 0; t < num_threads; ++t) {
        threads.emplace_back([&, t]() {
            if (t % 2 == 0) {
                for (int i = 0; i < ops_per_thread; ++i) {
                    stack.push(i);
                    push_count.fetch_add(1, std::memory_order_relaxed);
                }
            } else {
                for (int i = 0; i < ops_per_thread; ++i) {
                    if (stack.pop())
                        pop_count.fetch_add(1, std::memory_order_relaxed);
                }
            }
        });
    }

    for (auto& th : threads)
        th.join();

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    std::cout << "Push ops: " << push_count.load() << "\n";
    std::cout << "Pop ops:  " << pop_count.load() << "\n";
    std::cout << "(push - pop): "
              << push_count - pop_count << "\n";
    std::cout << "Time: " << duration << " ms\n";

    int remaining = 0;
    while (stack.pop())
        remaining++;

    std::cout << "Actually rem: " << remaining << "\n";

    assert(remaining == push_count - pop_count);

    return 0;
}
