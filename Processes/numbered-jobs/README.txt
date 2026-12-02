Numbered jobs and mutexes

Build in Linux or WSL with a C++17 compiler and CMake 3.22 or newer.
In CLion on Windows, use the WSL toolchain.

    cmake -S . -B build
    cmake --build build

Run the two versions as separate programs:

    ./build/numbered_jobs_unlocked
    ./build/numbered_jobs

Both versions start three workers. Each takes a job number, advances the
shared counter, prints the job, and sleeps briefly before trying again.

In unlocked.cpp, workers access the shared counter without synchronization.
This is a data race and has undefined behavior. A run may appear correct.

In main.cpp, one lock_guard covers the bounds check, reading the job number,
and incrementing the counter. Jobs 0 through 19 are each claimed once.
The guard releases the lock before printing and sleeping, so the lines can
appear out of order.
