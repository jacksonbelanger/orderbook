cmake_minimum_required(VERSION 3.16)
project(order_book_test LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(order_book_test
        main.cpp
        order_book.cpp
)