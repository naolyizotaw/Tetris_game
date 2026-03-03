<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-14-blue?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++14" />
  <img src="https://img.shields.io/badge/Raylib-4.5-green?style=for-the-badge&logo=data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAA4AAAAOCAYAAAAfSC3RAAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAAJcEhZcwAADsMAAA7DAcdvqGQAAABhSURBVDhPY/hPAWBEFkBXiKIJmYKsEE0TkIIrxKYJJo6sCZsmDIVENWFTiKKJkEKsmpA1YdOIVSGyJhQT8WnCUEjIj8gKCWoCuRMkjhckwROX0BWCKOxuxKYQBAACFiMPr8VtYAAAAABJRU5ErkJggg==&logoColor=white" alt="Raylib" />
  <img src="https://img.shields.io/badge/Platform-Windows-lightgrey?style=for-the-badge&logo=windows&logoColor=white" alt="Windows" />
  <img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge" alt="MIT License" />
</p>

<h1 align="center">
  <br>
  🟦🟨🟪🟧
  <br>
  TETRIS
  <br>
</h1>

<p align="center">
  <strong>A classic Tetris game built from scratch in C++ with Raylib</strong>
</p>

<p align="center">
  Clean, minimal, and satisfying — just blocks, gravity, and your reflexes.
</p>

---

## About

A faithful recreation of the classic Tetris experience, written in **C++14** and rendered with the lightweight **Raylib** graphics library. The entire game lives in a single source file — no bloat, no frameworks, just pure game logic.

## Features

- All **7 standard Tetriminos** — I, O, T, L, J, S, Z
- **Smooth piece movement** and rotation
- **Line clearing** with real-time score tracking
- **Game over detection** and instant restart
- Distinct colors for each block type
- Clean, minimalist UI with a side panel for score and stats

## Controls

| Key | Action |
|:---:|--------|
| `←` | Move left |
| `→` | Move right |
| `↑` | Rotate piece |
| `P` | Restart (after game over) |

## Scoring

| Lines Cleared | Points |
|:---:|:---:|
| 1 | 100 |
| 2 | 200 |
| 3 | 300 |

## Getting Started

### Prerequisites

- [Raylib 4.5](https://www.raylib.com/) installed at `C:/raylib/raylib`
- [w64devkit](https://github.com/skeeto/w64devkit) (MinGW toolchain) at `C:/raylib/w64devkit/bin`

### Build & Run

```bash
# Clone the repo
git clone https://github.com/YOUR_USERNAME/tetris.git
cd tetris

# Build
mingw32-make

# Run
./game.exe
```

Or open the project in **VS Code** and press `Ctrl+Shift+B` to build, then `F5` to run.

## Project Structure

```
.
├── main.cpp          # All game logic (~1600 lines)
├── Makefile          # Build configuration
├── LICENSE.txt       # MIT License
└── .vscode/          # VS Code build & debug configs
```

## Tech Stack

| Component | Technology |
|-----------|-----------|
| Language | C++14 |
| Graphics | Raylib 4.5 |
| Build System | GNU Make (MinGW) |
| Platform | Windows 10 / 11 |

## How It Works

The game runs a fixed-timestep loop where pieces fall at a constant rate. The 10×20 grid tracks locked cells, and each frame checks for completed rows to clear. All seven piece types are defined with their rotation states, and collision detection prevents illegal moves. When a new piece overlaps locked cells on spawn, it's game over.

## License

Distributed under the **MIT License**. See `LICENSE.txt` for details.

---

<p align="center">
  Built with caffeine and nostalgia.
</p>
