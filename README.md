# Rush Hour Game (C++ / OpenGL)

A 2D arcade driving simulator built in **C++** using **OpenGL** and **Object-Oriented Programming (OOP)** principles. Players take on the role of either a **Taxi Driver** or a **Delivery Driver**, navigating a procedurally generated city grid to pick up passengers or packages, avoid traffic and obstacles, manage fuel, and reach **100 points within 3 minutes**.

---

## Features

- **Dual Career Modes (Polymorphic Roles)**:
  - **Taxi Driver** (Yellow Car): Pick up passengers (`+10 pts`, `+$15` fare) and drop them at randomly generated green destinations.
  - **Delivery Driver** (Blue Car): Pick up packages (`+20 pts`, `+$25` fare) from building-side pickup points and deliver them to green drop-off zones.
  - **Random Role** option at game start, plus **mid-game role switching** at the grey Garage (`P`).
- **Procedural City Generation with Guaranteed Reachability**:
  - Generates a **35% buildings / 65% roads** city grid on every new match.
  - Uses **Breadth-First Search (BFS)** validation to guarantee all 4 corners and road cells are reachable.
  - Randomly places fuel stations along building-adjacent roads, trees, and obstacle crates.
- **Dynamic Traffic & Difficulty Scaling**:
  - Autonomous NPC cars continuously patrol the roads.
  - Every **2 completed jobs**, a new NPC car joins the grid and traffic speed increases.
- **Fuel & Economy System**:
  - Driving consumes fuel; refuel (`+40%` for `$10`) at any red **Fuel Station** (`F`).
- **Sound Effects**:
  - Native Windows audio playback (`winmm`) for pickups, drop-offs, refueling, role switching, and collisions.
- **Persistent Top-10 Leaderboard**:
  - Stores and sorts the top 10 high scores in `highscores.txt` using **binary file handling**.

---

## Object-Oriented Architecture

| Concept | Implementation |
|---|---|
| **Abstraction & Inheritance** | Abstract base class `Driver` (`include/Driver.h`) inherited by `TaxiDriver` and `DeliveryDriver`. |
| **Runtime Polymorphism** | `Player` holds a `Driver* role` pointer; scoring, fares, penalties, car color, and task messages resolve dynamically at runtime. |
| **Composition** | `Game` composes `Board`, `Player`, `Leaderboard`, and `Timer`; `Player` composes `Car` and `Driver*`; `Board` composes `Cell` grid, `Car`s, `Passenger`s, and `Package`s. |
| **Encapsulation** | Clean separation of headers (`include/`) and implementations (`src/`) with controlled state accessors and mutators. |

See the class diagram in [docs/UML_Class_Diagram.png](docs/UML_Class_Diagram.png).

---

## Controls

| Key / Input | Action |
|---|---|
| **Arrow Keys** | Drive Up / Down / Left / Right |
| **Spacebar** | Pick up passenger/package or drop off at the **GREEN** destination |
| **F** / **R** | Refuel at a red Fuel Station (`$10` for `+40%` fuel) |
| **P** | Open Role Switch menu when at the grey **Garage** (bottom-left) |
| **Mouse Click** | Navigate menus & buttons |
| **ESC** | Exit game |

---

## Scoring & Win Conditions

- **Win**: Score **100+ points** within **3 minutes (180 seconds)**.
- **Game Over**: Time expires (`< 100 pts`), fuel reaches `0%`, or score drops below `0`.
- **Penalties**:
  - Hit Passenger: `-5` (Taxi) / `-8` (Delivery)
  - Hit Obstacle (Tree / Crate): `-2` (Taxi) / `-4` (Delivery)
  - Hit NPC Car: `-3` (Taxi) / `-5` (Delivery)

---

## Project Structure

```text
.
├── assets/          # Sound effects (.wav)
├── docs/            # Project specification, rubric, and UML diagrams
├── include/         # C++ header files (.h)
├── src/             # C++ source files (.cpp)
├── build.bat        # Windows MinGW build script
├── Makefile         # Cross-platform Makefile (Windows MinGW / Linux)
└── README.md
```

---

## How to Build & Run

### Windows (MinGW `g++`)
No external DLLs or FreeGLUT installation required — the project includes a lightweight native Win32/WGL GLUT compatibility layer (`src/win32_glut.cpp`).

1. Run the build script:
   ```bat
   build.bat
   ```
   *(Or manually: `g++ -std=c++11 -Wall -Wextra -Iinclude src\*.cpp -o rush_hour.exe -lopengl32 -lglu32 -lgdi32 -lwinmm`)*
2. Launch the game:
   ```bat
   rush_hour.exe
   ```

### Linux (FreeGLUT)
1. Install OpenGL & FreeGLUT development libraries:
   ```bash
   sudo apt-get install freeglut3-dev libglu1-mesa-dev mesa-common-dev
   ```
2. Build and run:
   ```bash
   make
   ./rush_hour
   ```
