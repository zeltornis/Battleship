# BattleShip

A classic Battleship game built in C++ using the raylib graphics library.

## Gameplay

Players take turns shooting at each other's grids, trying to sink all enemy ships.
The game is played on two 10x10 grids — your fleet on the left, the target grid on the right.

### Ship Placement
- Left click to place a ship
- Right click to rotate between horizontal and vertical orientation
- Ships cannot be placed adjacent to each other

### Ships
By default the game uses the classic Russian ship set:
| Size | Count |
|------|-------|
| 4    | 1     |
| 3    | 2     |
| 2    | 3     |
| 1    | 4     |

### Turn Structure
- A coin flip decides who goes first
- Left clock in the target grid to make a shot
- On a miss, the turn passes to the opponent
- On a hit, the same player shoots again
- A sunk ship reveals all its surrounding cells as empty

### Bot AI
The bot opponent uses a two-phase strategy:
- **Hunt phase**: shoots randomly until it hits a ship
- **Target phase**: once a hit is found, follows up on neighboring cells to finish the ship off

## Building

This project is based on [raylib-quickstart](https://github.com/raylib-extras/raylib-quickstart),
which uses premake5 to generate build files. Raylib is included and built from source —
no separate installation is required.

### Windows (Visual Studio 2022)
1. Run `build-VisualStudio2022.bat`
2. Open the generated `.sln` file
3. Build and run from Visual Studio

### Windows (MinGW-W64)
1. Run `build-MinGW-W64.bat`
2. Run `make` in the project root

### Linux
1. CD into the `build` folder
2. Run `./premake5 gmake`
3. CD back to the project root
4. Run `make`

### MacOS
1. CD into the `build` folder
2. Run `./premake5.osx gmake`
3. CD back to the project root
4. Run `make`

## Project Structure

| File               | Description                                                   |
|--------------------|---------------------------------------------------------------|
| main.cpp           | Entry point, game loop                                        |
| Game.hpp / .cpp    | Top-level game state machine                                  |
| Grid.hpp / .cpp    | 10x10 grid logic, ship placement, shots                       |
| Cell.hpp           | Individual cell state and rendering                           |
| Actor.hpp          | Base class for Player and Bot                                 |
| Player.hpp         | Human player input and turn logic                             |
| Bot.hpp            | AI opponent logic                                             |
| RandomEngine.hpp   | Wrapper around std::mt19937                                   |
| Vector2Int.h       | Integer 2D vector with direction helpers and basic arithmetic |

## Future Work
- Multiplayer mode: Add options for hot seat and network multiplayer.
- UI: Add menu, settings, score, etc.
- Save/load.
- Add animations.
- Separate input logic from rendering.
- Smarter AI: check if there is enough space for ship in a given direction, smarter ship placement.

## License
This project is released under the MIT License. See LICENSE file for details.

