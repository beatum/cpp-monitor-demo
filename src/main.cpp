#include <chrono>
#include <iostream>
#include <thread>
#include <vector>
#include "BoundedBufferMonitor.hpp"

int main() {
    BoundedBufferMonitor<int> buf(5);

    std::thread producer([&] {
        for (int i = 1; i <= 20; ++i) {
            buf.put(i);
            std::cout << "Produced: " << i << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
        }
    });

    std::thread consumer([&] {
        for (int i = 1; i <= 20; ++i) {
            int x = buf.get();
            std::cout << "Consumed: " << x << "\n";
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    });

    producer.join();
    consumer.join();

    std::cout << "Done. Buffer size: " << buf.size() << "\n";
    return 0;
}
