# My solutions for AdventOfCode 2026

This repository is my solutions for the **[AdventOfCode 2026](https://adventofcode.com)** event.

It contains my [AdventOfCode library](https://github.com/Blastomanie/aoc-lib) and my [OpenGL library](https://github.com/Blastomanie/ogl).

## Installation

    git clone --recurse-submodules https://github.com/Blastomanie/AdventOfCode2026.git

## Build

    cmake -S . -B build # -DWITH_OGL=ON to compile with OpenGL library
    cmake --build build -j

## How to use it

There are two commands to run the code :
- dayxx : run only the dayxx
- all : run all days

```bash
./build/main <dayxx|all>
```

## Time Results

| Day | Part 1 | Part 2 | addons |
| :---: | :----: | :---: | :---: |
| 1 | 0.2 ms | 0.16 ms | |
| 2 | 4 us | 1 us | |
| 3 | 0.1 ms | 6 ms | |
| 4 | 0.17 ms | 6 ms | |
| 5 | 0.6 ms | 3.7 ms | |
| 6 | 0.7 ms | 0.6 ms | |
| 7 | 0.12 ms | 65 ms | (need to add a gauss solver to the aoc_lib) |
| 8 | 4 us | 1 us | |
| 9 | 10 ms | 0.3 s | (need to add a grid manipulator to the aoc_lib) |