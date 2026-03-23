cmake_minimum_required(VERSION 3.10)
project(cpp_database)

# Enforce modern C++17 standards
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/input_buffer.cpp
    src/lexer/lexer.cpp
    src/parser/parser.cpp
    src/vm/vm.cpp
    src/storage/table.cpp
    src/storage/pager.cpp
)

# Compile our main file into an executable called 'db'
add_executable(db ${SOURCES})
