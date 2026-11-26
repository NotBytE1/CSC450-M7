// CSC450 Portfolio Project Part 1: C++ Concurrency
// Thread 1 counts from 0 to 20. Only after it finishes, Thread 2 counts from 20 to 0.

#include <functional>
#include <iostream>
#include <thread>

// Update the shared counter and display values from 0 through 20.
void countUp(int& counter) {
    for (int number = 0; number <= 20; ++number) {
        counter = number;
        std::cout << "Thread 1 counting up: " << counter << '\n';
    }
}

// Start at Thread 1's final value and count down to 0.
void countDown(int& counter) {
    for (int number = counter; number >= 0; --number) {
        counter = number;
        std::cout << "Thread 2 counting down: " << counter << '\n';
    }
}

int main() {
    int counter = 0;

    std::cout << "Starting Thread 1...\n";
    std::thread firstThread(countUp, std::ref(counter));
    firstThread.join();  // Wait until the count reaches 20.

    std::cout << "Thread 1 finished at: " << counter << "\n\n";

    std::cout << "Starting Thread 2...\n";
    std::thread secondThread(countDown, std::ref(counter));
    secondThread.join();  // Wait until the count returns to 0.

    std::cout << "Thread 2 finished at: " << counter << '\n';
    return 0;
}
