# 🎄 Advent of Code 2026 (C++)

My attempt to solve [Advent of Code 2026](https://adventofcode.com/2026/) using C++.

I'm using this year's challenges to improve my C++ skills. I haven't worked with C++ extensively before, so these might be non-optimal solutions and occasionally C-style code.

**The main goal is learning, not writing perfect C++.**

## About

I will not use AI for any of the challenges, i don't want to ruin my experience with the puzzles, also i believe that i learn more about the language this way. All solutions are written and debugged by myself. 

- **Language:** C++20
- **Compiler:** GCC (`g++`)
- **Build system:** GNU Make

## Requirements

To compile and run this project, you need:

- A C++ compiler with C++20 support (GCC recommended)
- GNU Make

### Compile and run

Run a specific day's solution:

    make run DAY=01

Compile without running:

    make DAY=01

Clean generated binaries:

    make clean

Rebuild a specific day:

    make rebuild DAY=01

### Compile manually

    g++ -std=c++20 -Wall -Wextra -Wpedantic -O2 -Iinclude src/day01.cpp -o day01

    ./day01

## Project Structure

    2026/
    ├── inputs/         # Personal puzzle inputs - not commited.
    │   ├── day_01_input.txt
    │   └── day_02_input.txt
    │
    ├── src/            # Daily solutions
    │   ├── day01.cpp
    │   └── day02.cpp
    │
    ├── include/        # Shared headers and utilities
    │   └── utils.h
    │
    ├── bin/            # Compiled executables
    │
    └── Makefile

Each day has its own source file containing the solutions for Part 1 and Part 2.

## Resources

### Docs I used mainly: 

- [LearnCpp](https://www.learncpp.com/) – Learning C++ fundamentals and concepts.
- [cppreference](https://en.cppreference.com/w/cpp) – C++ language and standard library reference.


---

# My current progress:

| Day | ⭐ Part 1 | ⭐ Part 2 | Total |
|-----|----------|----------|-------|
| 01  | ⭐        | ⭐        | 2/2   |
| 02  | ⭐        | ⭐        | 2/2   |
| 03  | ⭐        | ⭐        | 2/2   |
| 04  | ⭐        | ⭐        | 2/2   |
| 05  | ⭐        | ⭐        | 2/2   |
| 06  | ⭐        | ⭐     | 2/2   |
| 07  | ⭐       |         | 1/2   |
| 08  | ⭐      |         | 1/2   |
| 09  |        |         | 0/2   |
| 10 |        |         | 0/2   |
| 11 |        |         | 0/2   |
| 12  |        |         | 0/2   |
| **Total** | **7** | **6** | **14/24** |