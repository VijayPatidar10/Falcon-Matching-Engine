# 1. Minimum CMake version required
cmake_minimum_required(VERSION 3.10)

# 2. Project ka naam
project(FalconMatchingEngine)

# 3. C++ ka version
set(CMAKE_CXX_STANDARD 17)

# 4. Include directory compiler ko bata de
include_directories(include)

# 5. Final Engine (Executable) kin files se milkar banega?
add_executable(FalconEngine src/main.cpp src/OrderBook.cpp)