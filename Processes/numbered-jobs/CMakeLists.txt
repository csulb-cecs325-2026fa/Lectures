cmake_minimum_required(VERSION 3.22)
project(numbered_jobs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(Threads REQUIRED)

add_executable(numbered_jobs_unlocked unlocked.cpp)
target_link_libraries(numbered_jobs_unlocked PRIVATE Threads::Threads)

add_executable(numbered_jobs main.cpp)
target_link_libraries(numbered_jobs PRIVATE Threads::Threads)
