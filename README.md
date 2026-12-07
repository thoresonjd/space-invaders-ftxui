<h1 align="center">░▒█ Space Invaders █▒░</h1>

An implementation of [Space Invaders](https://en.wikipedia.org/wiki/Space_Invaders) in modern C++ using [FTXUI](https://github.com/ArthurSonzogni/FTXUI).

## Demo

https://github.com/user-attachments/assets/b165d7c5-ab9b-4161-b548-b77ce2b222c5

## Author

Justin Thoreson

## Controls

| Key               | Action      |
|-------------------|-------------|
| `SPACE`           | Shoot       |
| `←` (left arrow)  | Move left   |
| `→` (right arrow) | Move right  |
| `A`               | Move left   |
| `D`               | Move right  |
| `Q`               | Quit        |

## Configuration File

The game reads its initial configuration from a file: `config.txt`.

The configuration file has the following format:

```
SpaceInvaders
playerLives=<lives>
swarmRows=<rows>
swarmCols=<columns>
```

| Key           | Description                           |
|---------------|---------------------------------------|
| `playerLives` | The player's number of starting lives |
| `swarmRows`   | The alien swarm's number of rows      |
| `swarmCols`   | The alien swarm's number of columns   |

Place the configuration file in the directory the game is ran from.

Should the configuration file be missing or invalid, the game will fall back to default values.

## Build & Run

Create a build folder under the project root and navigate to it:
```bash
mkdir build/ && cd build/
```

Configure CMake:
```bash
cmake ..
```

Build the project
```bash
cmake --build . [--config <Debug,Release>]
```

Run Space Invaders (Linux):
```bash
./SpaceInvaders
```

Run Space Invaders (Windows):
```cmd
<Debug,Release>\SpaceInvaders.exe
```
