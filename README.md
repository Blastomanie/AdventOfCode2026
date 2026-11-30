# Advent Of Code Template

This repository is a project template for the **[AdventOfCode](https://adventofcode.com)** event.

It contains my [AdventOfCode library](https://github.com/Blastomanie/aoc-lib) and my [OpenGL library](https://github.com/Blastomanie/ogl).

## Installation

    git clone --recurse-submodules git@github.com/Blastomanie/aoc-template

## Build

    cmake -S . -B build
    cmake --build build -j

## How to use it

There is a template day to copy&paste and adapt for the day :

##TYPE## : the type to treat the parsed file.<br>
##OUTPUT_TYPE## : the expected type desired for the day.<br>
Replace XX by the correct day.

    ./build/main <dayxx|all>

Moreover, the day_xx input and test files must be in the inputs/day_xx folder.

There're two commands to run the code :
- dayxx : run only the dayxx
- all : run all days