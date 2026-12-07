cmake_minimum_required(VERSION 3.28)
project(filesystem_demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(filesystem_demo main.cpp)

# Make the sample directory available when running from the build directory.
configure_file(data/example.txt data/example.txt COPYONLY)
configure_file(data/more/numbers.txt data/more/numbers.txt COPYONLY)
configure_file(data/more/more-numbers.txt data/more/more-numbers.txt COPYONLY)
configure_file(data/more/scores.csv data/more/scores.csv COPYONLY)
configure_file(data/more/notes.md data/more/notes.md COPYONLY)
configure_file(data/more/activity.log data/more/activity.log COPYONLY)
