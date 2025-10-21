cmake_minimum_required(VERSION 3.10)
project(BankAccountSimulation)

# Use C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add executable
add_executable(BankSim main.cpp)

# Link pthread (needed for std::thread)
find_package(Threads REQUIRED)
target_link_libraries(BankSim PRIVATE Threads::Threads)