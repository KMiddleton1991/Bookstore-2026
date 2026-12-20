cmake_minimum_required(VERSION 3.16)
project(Bookstore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(code
        src/main.cpp
        src/Account.cpp
        src/Book.cpp
        src/Log.cpp
        src/Parser.cpp
)