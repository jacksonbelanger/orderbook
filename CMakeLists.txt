cmake_minimum_required(VERSION 3.20)
project(orderbook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library target (the engine)
add_library(orderbook STATIC
        order_book.cpp
)
# If your headers are next to the cpp, expose current dir as public include path
target_include_directories(orderbook PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Executable target (the program you run)
add_executable(hpob
        main.cpp
)

# Link the exe against the library
target_link_libraries(hpob PRIVATE orderbook)
