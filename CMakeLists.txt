cmake_minimum_required(VERSION 3.20)
project(sandydb LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(sandydb src/main.cc src/memtable.cc src/coding.cc src/wal.cc src/db.cc)

target_compile_options(sandydb PRIVATE -Wall -Wextra)
target_compile_options(sandydb PRIVATE -fsanitize=address,undefined)
target_link_options(sandydb PRIVATE -fsanitize=address,undefined)
