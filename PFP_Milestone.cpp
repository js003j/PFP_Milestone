#include <iostream>     // For console input/output
#include <thread>       // For std::thread
#include <mutex>        // For std::mutex and std::lock_guard
#include <chrono>       // For std::chrono::milliseconds and sleep_for

// Declare a global mutex to synchronize console output between threads
std::mutex consoleMutex;

/*
 * Function: countUp
 * -----------------
 * Counts from 1 to 'limit' and prints each number to the console.
 * Uses a mutex to prevent threads from printing at the same time.
 */
void countUp(int limit) {
    for (int i = 1; i <= limit; ++i) {
        // Lock the mutex while printing to prevent output interleaving
        std::lock_guard<std::mutex> lock(consoleMutex);
        std::cout << "Counting Up: " << i << std::endl;

        // Sleep for 100 milliseconds to simulate work and allow context switching
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/*
 * Function: countDown
 * -------------------
 * Counts down from 'start' to 0 and prints each number to the console.
 * Uses a mutex to ensure thread-safe printing.
 */
void countDown(int start) {
    for (int i = start; i >= 0; --i) {
        // Lock the mutex for thread-safe output
        std::lock_guard<std::mutex> lock(consoleMutex);
        std::cout << "Counting Down: " << i << std::endl;

        // Sleep to simulate workload and make the output readable
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    std::cout << "Starting Thread 1: Counting Up..." << std::endl;

    // Create the first thread to count up to 20
    std::thread thread1(countUp, 20);

    // Wait for thread1 to finish before starting the second thread
    if (thread1.joinable()) {
        thread1.join();  // join ensures thread1 completes before continuing
    }

    std::cout << "Thread 1 complete. Starting Thread 2: Counting Down..." << std::endl;

    // Create the second thread to count down from 20 to 0
    std::thread thread2(countDown, 20);

    // Wait for thread2 to finish before ending the program
    if (thread2.joinable()) {
        thread2.join();
    }

    std::cout << "All threads completed successfully." << std::endl;
    return 0;
}
