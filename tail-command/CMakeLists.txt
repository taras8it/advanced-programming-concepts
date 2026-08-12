cmake_minimum_required(VERSION 3.23)
project(tail_command)

set(CMAKE_CXX_STANDARD 20)

add_executable(tail_command
        main.cpp src/file_watcher.cpp src/program.cpp)

