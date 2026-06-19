# MazeForge

A maze generation and solving visualizer built with C++20 and Qt6.

Watch three different algorithms carve a maze in slow motion, then see BFS or DFS hunt for the solution — step by step, cell by cell.

## Features

**Generation (animated)**
| Algorithm | Visual style |
|---|---|
| Recursive DFS | Deep winding corridors; backtracking clearly visible |
| Prim's | Organic blob growing outward from a seed |
| Kruskal's | Random wall removals scattered across the whole grid |

**Solving (animated)**
| Algorithm | Guarantee |
|---|---|
| BFS | Always finds the shortest path |
| DFS | Explores deep first; path may be longer |

**Controls**
- Maze size: 5×5 up to 100×100
- Animation speed slider (slow → ~60 fps)
- Generate, Solve, and Reset buttons
- Status bar shows path length after solving

## Color legend

| Color | Meaning |
|---|---|
| Green | Start cell |
| Purple | End cell |
| Orange | Cell currently being processed |
| Yellow | Frontier (Prim's only) |
| Light grey | Carved / visited cell |
| Blue | Explored by solver |
| Red | Final solution path |

## Build

Requires **Qt6**, **CMake ≥ 3.22**, **Ninja**, and a C++20 compiler.
Tested with MSYS2 MinGW64 (GCC 16) on Windows 11.

### 1 — Install dependencies (MSYS2 MinGW64 shell)

```bash
pacman -S mingw-w64-x86_64-qt6-base \
           mingw-w64-x86_64-cmake \
           mingw-w64-x86_64-ninja \
           mingw-w64-x86_64-gcc
```

### 2 — Configure (PowerShell)

```powershell
C:\msys64\mingw64\bin\cmake.exe -B build -S . -G Ninja `
  -DCMAKE_CXX_COMPILER=C:/msys64/mingw64/bin/g++.exe `
  -DCMAKE_PREFIX_PATH=C:/msys64/mingw64 `
  -DCMAKE_BUILD_TYPE=Release
```

### 3 — Build

```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
C:\msys64\mingw64\bin\ninja.exe -C build
```

### 4 — Run

```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
.\build\MazeForge.exe
```

## Tests

```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
.\build\MazeForge_tests.exe
```

Tests cover:
- Grid reset, wall removal, bounds checking, neighbor counting
- All three generators produce fully connected (perfect) mazes
- BFS and DFS both find a path; BFS path length is <= DFS path length

## Project structure

```
MazeForge/
├── include/
│   ├── gui/            cell.h  grid.h  mainwindow.h  mazewidget.h
│   ├── algorithms/     recursivedfs.h  prismalgorithm.h  kruskalsalgorithm.h
│   └── utils/          mazegenerator.h  mazesolver.h  bfssolver.h  dfssolver.h
├── src/
│   ├── gui/            grid.cpp  mainwindow.cpp  mazewidget.cpp
│   ├── algorithms/     recursivedfs.cpp  prismalgorithm.cpp  kruskalsalgorithm.cpp
│   ├── utils/          mazegenerator.cpp  mazesolver.cpp  bfssolver.cpp  dfssolver.cpp
│   └── main.cpp
├── tests/
│   └── test_maze.cpp
└── CMakeLists.txt
```

## How it works

All three generators pre-compute the full animation sequence upfront in `initialize()`, storing each frame as a `StepRecord`. A `QTimer` replays one record per tick, mutating the `Grid` in place. `paintEvent` reads the grid state directly — no intermediate copy needed.

Solvers follow the same pattern: BFS/DFS runs to completion recording each explored cell and the final path, then the timer replays the sequence.
