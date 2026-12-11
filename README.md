# Lattice Gas Automata (LGA)

A 2D **Lattice Gas Automaton** (HPP model) simulation written in C++ with SFML.
Gas particles move on a square grid, collide, and bounce off walls. A chamber with a partition and a small opening shows how an uneven initial distribution evolves toward a uniform one.

## Overview

LGA is one of the first cellular automata used to model gas dynamics (Hardy, Pomeau, de Pazzis, 1973). Despite very simple local rules, the system reproduces macroscopic behaviour such as diffusion and density equalization.


## How the model works

- Each cell holds **4 binary variables**, one per direction (right, up, left, down). `1` means a particle moving in that direction is present, so a cell can contain 0 to 4 particles (exclusion principle).
- Every cell has two sets of variables: **input (`in`)** and **output (`out`)**.
- One time step = **collision**, then **streaming**.

### Collision

Computed locally from the cell's own inputs. Only head-on pairs change direction:

| Input (R,U,L,D) | Output (R,U,L,D) |
|---|---|
| (1,0,1,0) | (0,1,0,1) |
| (0,1,0,1) | (1,0,1,0) |
| any other state | unchanged |

Three or four particles in a cell pass through without changing direction. The rules conserve particle count and momentum.

### Streaming with bounce-back

Each cell pulls particles from its neighbours: the input for direction `d` comes from the output of the neighbour "behind" it. If that neighbour is a wall, the cell takes its own particle that was moving toward the wall and reverses it (`(d + 2) % 4`), so the particle bounces back. Cells outside the grid are treated as walls, so one condition handles the borders and the partition.

```cpp
if (mesh.isWall(sx, sy))
    mesh.In(x, y, d) = mesh.Out(x, y, (d + 2) % 4);   // bounce-back
else
    mesh.In(x, y, d) = mesh.Out(sx, sy, d);           // normal transport
```

Because collision reads only `in` and writes only `out` (and streaming does the opposite), cells are independent within each operation, which makes the algorithm easy to parallelize.

### Initial conditions

The chamber has outer walls and a vertical partition at one third of the width with an opening. The left chamber is filled randomly: each input variable becomes `1` with probability `p = 0.20` (about 0.8 particles per cell on average). The right chamber starts empty.

## Visualization

Cells are coloured by the number of particles they contain:

| Particles | Colour |
|---|---|
| 1 | blue |
| 2 | teal / green |
| 3 | yellow / orange |
| 4 | red |

Empty cells show the background colour, walls are light grey. The whole grid is drawn with a single `sf::VertexArray`.

## Results

| Initial state | Transitional state | Final state |
<img width="558" height="558" alt="image" src="https://github.com/user-attachments/assets/e82d87b9-d992-4460-84a3-684708981381" />
<img width="558" height="558" alt="image" src="https://github.com/user-attachments/assets/5aa76c35-55ea-4630-b910-18bb61958951" />
<img width="556" height="557" alt="image" src="https://github.com/user-attachments/assets/c4246743-7e61-43c0-a9a9-d3c12e9bce72" />
<img width="560" height="555" alt="image" src="https://github.com/user-attachments/assets/859c162f-db0a-4365-986e-4a82437e0a17" />

Gas flows through the opening into the empty chamber, forms a jet, and finally spreads over the whole area. Since the left chamber is about one third of the fluid area, the final density is about one third of the initial one, with local random fluctuations (statistical equilibrium).

## Controls

| Key | Action |
|---|---|
| `R` | Restart with a new random initial state |
| `Space` | Pause / resume |
| `N` or `→` | Single step (while paused) |
| `↑` / `↓` | Double / halve simulation steps per frame (1–64) |
| `1`–`4` | Test scenarios with 1 to 4 particles |
| `Esc` | Quit |

### Test scenarios

Scenarios `1`–`4` place a few particles so that they meet in one cell, and start paused for step-by-step inspection:

1. one particle, which reflects from a wall,
2. two particles head-on, which turn by 90° after collision,
3. three particles, which pass through unchanged,
4. four particles, which pass through unchanged.

## Project structure

```
├── main.cpp       # entry point
├── App.h/.cpp     # window, main loop, input handling
├── Core.h/.cpp    # Mesh (grid state) and Core (collision, streaming, init, tests)
└── Renderer.h/.cpp# drawing the grid with SFML
```


## Limitations

The model is fully reversible and runs on a square lattice, which causes anisotropy and non-physical behaviour (e.g. extra conserved quantities). These limitations motivated the later development of FHP models and the Lattice Boltzmann Method.

