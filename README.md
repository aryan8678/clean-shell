# Custom C++ Shell

This is a custom-built, POSIX-compliant shell implemented in C++. It is capable of interpreting shell commands, running external programs, and executing built-in commands like `cd`, `pwd`, `echo`, and more.

## Features
- Command parsing and execution
- Built-in commands
- Process forking and external binary execution
- REPL (Read-Eval-Print Loop)

## Prerequisites
- C++ compiler supporting C++23
- CMake (version 3.13 or higher)
- Make (or another CMake-supported build tool)
- GNU Readline library

## Building the Shell
To compile the shell, run the following commands from the project root:

```bash
# Configure the build with CMake
cmake -B build -S .

# Compile the project
cmake --build ./build
```

## Running the Shell
After building, you can start the shell by running:

```bash
./build/shell
```
