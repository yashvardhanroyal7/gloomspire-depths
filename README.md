# Gloomspire Depths

A 2D dungeon maze game built in C++ with raylib. Guide a wizard through five levels, find the key, and reach the door before time runs out—while avoiding a moving enemy.

## Gameplay

- Five grid-based levels loaded from text files
- A randomly chosen key location on each level
- Enemy movement, wall collision, a countdown timer, and sound effects
- A menu, instructions screen, and session event log

Press **Enter** on the title screen, then **1** to start. Move with **W, A, S, D**. Collect the key and reach the door before the timer expires. Press **F11** to toggle fullscreen. The menu also contains in-game instructions.

## Build and run

Requires a C++20 compiler, make, pkg-config, and raylib 6.0. On macOS, install raylib and pkg-config with Homebrew:

```sh
brew install raylib pkgconf
make
./game
```

Run the game from the repository root so it can find its assets. The game writes a session log to `src/Actions.txt`.

The included raylib-cpp headers provide the C++ wrapper; raylib itself must be installed separately. The original course environment used a Linux-specific makefile and precompiled libraries; the build above uses an installed raylib instead.

## Project structure

- `game.cpp` — game loop, screens, level loading, and state transitions
- `src/Player.*` and `src/Enemy.*` — player and enemy behavior
- `assets/` — level layouts, sprites, and audio used by the game
- `includes/cs141random.h` and `src/cs141random.cpp` — course-provided random number utility
- `rayincludes/` — included raylib-cpp wrapper and raylib headers

## Credits

Created by **Yashvardhan Royal, Alexandra Restrepo, and Shamara Henderson** for UIC CS 141, Fall 2026, with project mentorship from Vianney Contreras. The project builds on the course template and random-number utility by Adam T. Koehler and uses [raylib](https://www.raylib.com/) and [raylib-cpp](https://github.com/RobLoach/raylib-cpp). The original archive did not identify the sources or licenses of the included artwork and audio; their provenance needs verification.
