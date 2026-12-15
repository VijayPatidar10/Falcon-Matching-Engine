cmake_minimum_required(VERSION 3.14)
project(FalconMatchingEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(falcon src/OrderBook.cpp)
target_include_directories(falcon PUBLIC include)

add_executable(FalconEngine src/main.cpp)
target_link_libraries(FalconEngine PRIVATE falcon)

add_executable(falcon_bench bench/bench_orderbook.cpp)
target_link_libraries(falcon_bench PRIVATE falcon)

enable_testing()
add_executable(falcon_tests tests/test_orderbook.cpp)
target_link_libraries(falcon_tests PRIVATE falcon)
add_test(NAME orderbook COMMAND falcon_tests)
