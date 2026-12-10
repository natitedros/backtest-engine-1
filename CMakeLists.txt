cmake_minimum_required(VERSION 3.20)
project(orderbook CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(orderbook src/order_book.cpp)
target_include_directories(orderbook PUBLIC include)

enable_testing()
add_executable(orderbook_tests tests/order_book_test.cpp)
target_link_libraries(orderbook_tests orderbook GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(orderbook_tests)