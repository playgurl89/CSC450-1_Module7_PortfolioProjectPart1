/*
 * main.cpp
 *
 *  Created on: Dec 2, 2026
 *      Author: samanthawidell
 */


#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

// Shared variables used to coordinate the two threads
std::mutex counterMutex;
std::condition_variable counterCondition;
bool firstThreadFinished = false;

// Thread 1: Counts upward from 1 to 20
void countUp()
{
    std::cout << "\nThread 1 - Counting Up:\n";

    for (int counter = 1; counter <= 20; counter++)
    {
        std::cout << counter << std::endl;
    }

    std::cout << "Thread 1 has completed.\n";

    // Update shared state while holding the mutex
    {
        std::lock_guard<std::mutex> lock(counterMutex);
        firstThreadFinished = true;
    }

    // Notify Thread 2 that Thread 1 has finished
    counterCondition.notify_one();
}

// Thread 2: Waits for Thread 1, then counts downward from 20 to 0

void countDown()
{
    {
        std::unique_lock<std::mutex> lock(counterMutex);

        // Wait until Thread 1 signals completion
        while (!firstThreadFinished)
        {
            counterCondition.wait(lock);
        }
    }

    std::cout << "\nThread 2 - Counting Down:\n";

    for (int counter = 20; counter >= 0; counter--)
    {
        std::cout << counter << std::endl;
    }

    std::cout << "Thread 2 has completed.\n";
}


// Main function: Creates and manages both threads
int main()
{
    std::cout << "Starting concurrent counter program...\n";

    // Create the two threads
    std::thread threadTwo(countDown);
    std::thread threadOne(countUp);

    // Wait for both threads to finish execution
    threadOne.join();
    threadTwo.join();

    std::cout << "\nProgram finished successfully.\n";

    return 0;
}



