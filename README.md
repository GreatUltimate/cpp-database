# C++ Database (from scratch)

A simplistic, persistent SQL-like database engine built entirely in C++. This project demonstrates the core internals of how a database functions, including a Lexer, Parser, Virtual Machine, and a Pager for disk persistence.

## Features

- **SQL Frontend**: A custom Lexer and Parser capable of handling `INSERT` and `SELECT` commands.
- **In-Memory Virtual Machine**: Executes parsed statements against an in-memory data representation.
- **Disk Persistence**: Uses a 4KB-page-based Pager to read and write rows to a binary file, ensuring data survives across sessions.
- **B-Tree-Inspired Structure**: Organized into leaf nodes to manage records efficiently on disk.
- **Modular Design**: Clean separation between the compiler frontend and the storage backend.

## Architecture

1. **REPL**: The entry point for user interaction.
2. **Lexer**: Tokenizes input strings (handling identifiers, keywords, and special characters).
3. **Parser**: Validates syntax and generates a `Statement` for the VM.
4. **Virtual Machine**: Processes statements and manages data consistency.
5. **Pager**: Handles low-level disk I/O, providing an abstraction for 4KB memory blocks.

## Getting Started

### Prerequisites

- A C++17 compatible compiler (e.g., `g++` or `clang++`).
- `make` (optional, for use with CMake if available).

### Build Instructions

From the root project directory:

```bash
g++ -std=c++17 -Iinclude src/main.cpp src/input_buffer.cpp src/lexer/lexer.cpp src/parser/parser.cpp src/vm/vm.cpp src/storage/table.cpp src/storage/pager.cpp -o db
```

### Usage

Run the database with a filename to specify the storage file:

```bash
./db my_database.db
```

Supported commands:
- `INSERT <id> <username> <email>`
- `SELECT`
- `.exit` (Saves and exits)

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
