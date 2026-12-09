# CMSC-202-Project-2
I’ll inspect the repository structure and key source files, then prepare a concise README-oriented overview.I need to inspect the implementation and build instructions to write an accurate README.# CMSC-202-Project-2

A console-based C++ implementation of Doodle God for UMBC CMSC 202. Players combine discovered elements to create new elements using recipes loaded from a text file.

## Features

- Names the player's Doodle God
- Starts with Air, Earth, Fire, and Water
- Combines two known elements
- Loads 139 elements and recipes from a text file
- Tracks combination attempts and duplicate discoveries
- Displays the player's element collection and score
- Provides an interactive text menu

## Project Structure

- `proj2.cpp` – Program entry point
- `Game.h` / `Game.cpp` – Game flow, menus, combinations, and scoring
- `DoodleGod.h` / `DoodleGod.cpp` – Player state and discovered elements
- `Element.h` – Element data structure
- `proj2_recipes.txt` – Element names and recipe combinations
- `makefile` – Build and run commands

## Requirements

- C++ compiler with g++ support
- GNU Make
- Linux, macOS, or another environment with a compatible shell

## Building

```bash
make proj2
```

## Running

```bash
make run
```

You can also run the executable directly:

```bash
./proj2
```

## Cleaning Build Files

```bash
make clean
```
