# CMSC-202-Project-2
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
