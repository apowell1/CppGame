# Flatulan Game (CS 31 C++ Project)

A turn-based, 2D terminal grid simulation game implemented in modern C++. The player navigates a city grid populated by wandering Flatulans, attempting to convert all Flatulans through preaching before their health is depleted by adjacent attacks.

---

## Overview & Gameplay Mechanics

The game takes place on a 2D discrete grid (default $9 \times 9$) containing:
- **Player (`@`)**: Controlled by the user via terminal inputs. Starts at a random coordinate with a configured health level (default 12).
- **Flatulans (`F` or digits `2`–`9`)**: Roam the grid randomly one step per turn (UP, DOWN, LEFT, RIGHT).
- **Collisions & Multiple Enemies**: If multiple Flatulans occupy the same coordinate, the grid displays the exact count (`2` through `8`, or `9` if $> 8$).

### Rules & Mechanics:
1. **Movement (`u`/`d`/`l`/`r`)**: The player can move one step Up, Down, Left, or Right into an empty cell. Players cannot move into a cell currently occupied by a Flatulan.
2. **Preaching (Empty Enter / Return)**: Instead of moving, the player can preach to all orthogonally and diagonally adjacent Flatulans (the 8 surrounding squares). Each adjacent Flatulan has a $2/3$ probability of being successfully converted (removed from the city).
3. **Flatulan Attacks**: After the player moves or preaches, all remaining Flatulans move randomly. Any Flatulan that ends its turn orthogonally adjacent (Up, Down, Left, Right) to the player inflicts 1 point of damage.
4. **Win Condition**: Convert all Flatulans in the city (`flatulanCount() == 0`).
5. **Loss Condition**: Player health drops below 1 (`isPassedOut() == true`).
6. **Quit (`q`)**: Exit the game immediately.

---

## Mathematical & Probabilistic Modeling

The simulation models discrete 2D spatial stochastic processes, Markovian random walks on bounded lattices, and Bernoulli trials:

### 1. Bounded 2D Random Walk (Markov Chain on a Finite Lattice)
Each Flatulan moves on a discrete 2D lattice \(S = \{1, \dots, R\} \times \{1, \dots, C\}\). Let \((r_t, c_t) \in S\) denote the coordinate of a Flatulan at turn \(t\). The transition probability to state \((r_{t+1}, c_{t+1})\) is governed by uniform selection over valid orthogonal steps \(D = \{\text{UP}, \text{DOWN}, \text{LEFT}, \text{RIGHT}\}\):
\[
P((r_{t+1}, c_{t+1}) \mid (r_t, c_t)) = \frac{1}{|D|} \sum_{d \in D} \mathbf{1}_{\{\text{step}(r_t, c_t, d) = (r_{t+1}, c_{t+1})\}}
\]
Subject to reflective boundary conditions (if a proposed step falls out of bounds or attempts to step directly onto the player's coordinate \((r_{\text{player}}, c_{\text{player}})\), the position remains unchanged: \((r_{t+1}, c_{t+1}) = (r_t, c_t)\)).

### 2. Preaching & Conversion Dynamics (Independent Bernoulli Trials)
Let \(N_{\text{adj}}\) be the number of Flatulans in the Chebyshev-1 neighborhood (Moore neighborhood) of the player:
\[
\mathcal{N}(r_p, c_p) = \left\{ (r, c) \in S \mid \max(|r - r_p|, |c - c_p|) = 1 \right\}
\]
When the player preaches, each Flatulan \(k \in \mathcal{N}(r_p, c_p)\) undergoes an independent Bernoulli trial with success parameter \(p = \frac{2}{3}\):
\[
X_k \sim \text{Bernoulli}\left(p = \frac{2}{3}\right)
\]
The total number of converted Flatulans \(K\) in a single preach action follows a Binomial distribution:
\[
K \sim \text{Binomial}\left(N_{\text{adj}}, \frac{2}{3}\right), \quad \mathbb{E}[K] = \frac{2}{3} N_{\text{adj}}, \quad \text{Var}(K) = \frac{2}{9} N_{\text{adj}}
\]

### 3. Attack Coupling (von Neumann Neighborhood)
At the conclusion of each turn, damage is inflicted deterministically by all Flatulans in the Manhattan-1 neighborhood (von Neumann neighborhood) of the player:
\[
\mathcal{V}(r_p, c_p) = \left\{ (r, c) \in S \mid |r - r_p| + |c - c_p| = 1 \right\}
\]
Total health damage per turn \(\Delta H\) is the random variable:
\[
\Delta H = \sum_{k=1}^{N_{\text{total}}} \mathbf{1}_{\{(r_k, c_k) \in \mathcal{V}(r_p, c_p)\}}
\]
Survival to turn \(T\) requires \(\sum_{t=1}^T \Delta H_t < H_{\text{init}}\).

---

## Tech Stack & Language Features

- **Language**: C++ (C++11/C++14/C++17 compatible)
- **Namespace**: `cs31`
- **Standard Library Components**: `<iostream>`, `<random>`, `<string>`, `<utility>`, `<cstdlib>`, `<cstring>`
- **Project Structure**: Xcode project bundle (`Flatulan_Game.xcodeproj`) and portable standard C++ source files.

---

## Repository Structure

```
.
├── Flatulan_Game/
│   ├── City.hpp / City.cpp              # City grid management, rendering, and entity lifecycle
│   ├── Player.hpp / Player.cpp          # Player position, health, movement, and preaching logic
│   ├── Flatulan.hpp / Flatulan.cpp      # Flatulan enemy movement and conversion probability
│   ├── Game.hpp / Game.cpp              # Game initialization and main interactive loop
│   ├── GlobalsAndUtilities.h            # Legacy header include
│   ├── Utilties_Globals.hpp / .cpp      # Global constants, direction decoder, random engine, clearScreen
│   └── main.cpp                         # Game entry point
└── Flatulan_Game.xcodeproj/             # Apple Xcode project configuration
```

---

## Compilation & Execution

### Option 1: Direct Command Line (GCC / Clang)

Compile with any standard C++ compiler on Linux or macOS:

```bash
# Compile all source files
g++ -std=c++17 Flatulan_Game/*.cpp -o flatulan_game

# Run the game
./flatulan_game
```

Or using Clang:

```bash
clang++ -std=c++17 Flatulan_Game/*.cpp -o flatulan_game
./flatulan_game
```

### Option 2: Apple Xcode (macOS)

Open `Flatulan_Game.xcodeproj` in Xcode and click **Run** (Product > Run or `Cmd+R`).

---

## Controls & Command Summary

| Command | Action |
|---|---|
| `u` + `Enter` | Move player UP one cell (if unoccupied) |
| `d` + `Enter` | Move player DOWN one cell (if unoccupied) |
| `l` + `Enter` | Move player LEFT one cell (if unoccupied) |
| `r` + `Enter` | Move player RIGHT one cell (if unoccupied) |
| `Enter` (empty) | Preach to all 8 surrounding cells (2/3 chance to convert each) |
| `q` + `Enter` | Quit game |

---

## Key Classes & Architecture

| Class / File | Description | Reuse & Extension |
|---|---|---|
| `cs31::City` | Manages the dynamic array of `Flatulan*` pointers (up to `MAXFLATULANS = 120`), grid boundaries (`MAXROWS = 20`, `MAXCOLS = 30`), player pointer, and screen display rendering. | Can be extended with obstacles, walls, or different grid sizes. |
| `cs31::Player` | Encapsulates player state (`mRow`, `mCol`, `mAge`, `mHealth`), movement boundary checks, damage reception, and preaching initiation. | Can be extended with special items or health power-ups. |
| `cs31::Flatulan` | Encapsulates enemy state, pseudo-random step choices, and conversion test (`possiblyGetConverted()`). | Can be subclassed into different enemy types with varying speed or conversion resistance. |
| `cs31::Game` | Sets up the board, randomly distributes the player and Flatulans, and runs the turn loop in `play()`. | Can be customized with command-line arguments for custom board dimensions and difficulty levels. |
| `cs31::randInt(min, max)` | Thread-safe, uniform pseudo-random number generator using `std::random_device` and `std::uniform_int_distribution`. | Reusable utility for grid simulations. |

---

## Limitations & Project Status

- Console-based UI utilizing ANSI escape sequences (or Windows console API) for screen clearing.
- Fixed maximum capacity limits (`MAXROWS = 20`, `MAXCOLS = 30`, `MAXFLATULANS = 120`).
