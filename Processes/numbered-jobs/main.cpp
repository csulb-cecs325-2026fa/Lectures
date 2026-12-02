#include <chrono>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

constexpr int jobCount {20};

// Run jobs until all jobs are complete, but synchronize acccess to the next job counter
// using a mutex.
void runJobs(int workerNumber, int* nextJob, std::mutex* mutex) {
    while (true) {
        int job; // we'll make a copy of the next job counter, before incrementing it.
        {
            std::lock_guard<std::mutex> lock {*mutex};
            // We won't get to this line until it's our turn to use the mutex.

            // Stop looping if we've processed all jobs.
            if (*nextJob >= jobCount) {
                return;
            }
            // Otherwise, record what job we're responsible for, and increment the counter.
            job = *nextJob;
            ++(*nextJob);
        } // Release the lock_guard, which lets the next thread access the mutex.


        std::cout << "Worker " << workerNumber << ": job " << job << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        // Job "complete"!
    }
}

int main() {
    int nextJob {};
    std::mutex mutex;
    std::thread a {runJobs, 1, &nextJob, &mutex};
    std::thread b {runJobs, 2, &nextJob, &mutex};
    std::thread c {runJobs, 3, &nextJob, &mutex};
    a.join();
    b.join();
    c.join();
}
