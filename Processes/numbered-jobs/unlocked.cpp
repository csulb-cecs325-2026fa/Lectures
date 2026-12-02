#include <chrono>
#include <iostream>
#include <string>
#include <thread>

constexpr int jobCount {20};

// Run jobs until all jobs have been finished, but make no attempt to
// synchronize access to the next job counter.
void runJobs(int workerNumber, int* nextJob) {
    // Intentional data race for the lecture demonstration.
    while (*nextJob < jobCount) {
        // Figure out what job we're responsible for.
        int job = *nextJob;

        // Increment the job counter so the next thread works on the next job.
        ++(*nextJob);

        // Now "do" the job.
        std::cout << "Worker " << workerNumber << ": job " << job << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        // Job "complete"!
    }
}

int main() {
    int nextJob {};
    // Start three threads running jobs.
    std::thread a {runJobs, 1, &nextJob};
    std::thread b {runJobs, 2, &nextJob};
    std::thread c {runJobs, 3, &nextJob};
    a.join();
    b.join();
    c.join();
}
