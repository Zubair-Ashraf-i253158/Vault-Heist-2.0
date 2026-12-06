# 🗝️ Vault Heist 2.0: The Escape Network

<div align="center">

![Vault Heist 2.0 Banner](SFML_VS_Setup_2026/assests/backk.png)

**An interactive C++ graph-algorithms strategy game powered by custom Adjacency Lists, Shortest Paths, MSTs, Topological Sorting, and Max Flow**

[![Made with SFML](https://img.shields.io/badge/Made%20with-SFML%202.x-00ADD8?style=for-the-badge&logo=cplusplus&logoColor=white)](https://www.sfml-dev.org/)
[![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue?style=for-the-badge&logo=cplusplus)](https://en.cppreference.com/)
[![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows)](https://www.microsoft.com/windows)
[![DSA Project](https://img.shields.io/badge/DSA-Deliverable%2002-crimson?style=for-the-badge)](https://www.nu.edu.pk/)

---

### 👨‍💻 Developed by

| Developer | Roll No | Institution |
|:---|:---:|:---|
| **Zubair Ashraf** | 25I-3158 | FAST-NU Islamabad |
| **Abdullah Saqib** | 25I-2020 | FAST-NU Islamabad |

**Course:** Data Structures & Algorithms (CS2001) — Deliverable 02  
**University:** FAST National University of Computer and Emerging Sciences, Islamabad

</div>

---

## 🚪 About the Game

**Vault Heist 2.0: The Escape Network** picks up right after the vault breach. The city alarm has been triggered, and the player must navigate a network of city districts connected by streets from the **Vault District** to the **Airfield**.

In this game, **districts are vertices** and **streets are edges**—edge weights represent travel costs, directions represent one-way streets, and capacities represent maximum escape flow. Instead of passively watching animations, the player actively makes algorithmic decisions at every step while monitoring live queues, stacks, distance tables, in-degrees, and residual capacities in the **State Panel**.

> *"No STL containers (only `std::string`). Built from scratch with custom adjacency lists, Union-Find, independent validation, and pure C++ algorithmic logic."*

---

## 🎮 Core Features

### 🏆 5 Campaign Acts (10 Interactive Missions)

#### Act 1: Learning the City Map (Representations & Traversal)
- **1.1 Map the City:** Switch live between Adjacency List, Adjacency Matrix, and Edge List views; inspect districts to answer degree, neighbor, and representation questions.
- **1.2 Scout the Districts:** Choose traversal steps in **BFS (Queue)** or **DFS (Stack)** mode, watch the live frontier update, identify disconnected **connected components**, and detect an **undirected cycle**.

#### Act 2: Fastest Escape Routes (Shortest Paths)
- **2.1 Fastest Escape (Dijkstra):** Select the unsettled district with the smallest tentative distance, relax outgoing edges, and reconstruct the optimal escape path from Vault to Airfield.
- **2.2 Toll Trap (Bellman-Ford):** Execute edge-relaxation passes across directed streets with negative toll rebates while keeping true negative weights intact, and check for source-reachable negative cycles.

#### Act 3: Connecting the City Cheaply (Minimum Spanning Trees)
- **3.1 Build the Tunnel (Kruskal + Union-Find):** Process streets in nondecreasing weight order; **Accept** edges connecting different components and **Skip** edges that form cycles.
- **3.2 Power the District (Prim):** Grow a Minimum Spanning Tree outward from the Vault by always selecting the cheapest crossing edge to an outside district.

#### Act 4: Planning & Splitting the Crew (DAGs & Coloring)
- **4.1 Schedule the Heist (Kahn's Topological Sort):** Schedule one-way heist tasks with `in-degree = 0` in valid prerequisite order, or report a directed cycle if no ordering exists.
- **4.2 Crew Assignment (Bipartite BFS):** Two-color city districts into **Team 1 (Blue)** and **Team 2 (Green)** using BFS so no street connects two districts on the same team.

#### Act 5: Weak Spots & Final Escape (Connectivity & Flow)
- **5.1 Find Weak Point (Bridges & Articulation Points):** Identify critical choke-point districts and bridge streets whose removal disconnects the city network.
- **5.2 Escape Capacity (Edmonds-Karp Max Flow):** Find augmenting paths via BFS, push bottleneck flow through one-way capacity streets, and verify **Max-Flow = Min-Cut** equality.

### ⏱️ Heat Meter, Auto-Fail & Star Scoring

- **Route-Level Heat Budget (Level 2.1 Dijkstra only):**

  \[
  \text{Heat Capacity} = \lceil 1.5 \times \text{Reference Optimal Path Cost} \rceil + 2
  \]

- **Negative-Weight Rule (Level 2.2 Bellman-Ford):** Algorithmic edge weights remain unchanged; gameplay mistakes are tracked separately via a non-negative penalty.
- **Auto-Complete & Auto-Fail:** Completing a mission's objective immediately opens the **Mission Cleared** screen; exhausting the heat or mistake budget (`3` mistakes on non-route missions) immediately triggers **Mission Failed** with a restart option.
- **Star Rating:**
  - ⭐⭐⭐ : Valid optimal result with **0 mistakes**
  - ⭐⭐ : Within \(1.25 \times\) reference cost with \(\le 1\) mistake (route) / 1 mistake (non-route)
  - ⭐ : Valid completion before heat/mistake budget is exhausted
  - ❌ : Invalid result or budget exhausted (`0 stars`; restart allowed)

---

## 🏛️ System Architecture

The project strictly separates **pure C++ graph algorithms and validation** from the **SFML graphical interface**.

```text
[ Graph & Algorithms Layer ]   Pure C++ (Zero SFML headers)
        │                      Graph, UnionFind, GraphAlgorithms, Validator, ScoreManager
        ▼
[ Level Controller ]           LevelManager
        │                      Loads 10 predefined city graphs, tracks interactive state & objectives
        ▼
[ SFML Visualization & UI ]    Renderer, StatePanel, UIManager, main.cpp
                               Draws graph highlights, live state panel, audio, and screen transitions
```

### Scratch-Built Components (No STL)

- **Graph:** Fixed-capacity vertex/edge arrays paired with a custom linked-list adjacency list (`AdjNode*`), supporting both directed and undirected graphs with weights and capacities.
- **UnionFind:** Disjoint Set Union with path compression and union by rank for Kruskal's MST.
- **GraphAlgorithms:** Independent implementations of all 10 required algorithms returning structured `SimpleAlgoResult` records.
- **Validator:** Independent verification of shortest-path sums, MST edge counts/weights, topological ordering invariants, bipartite coloring, and max-flow values. The verdict is shown on the Result screen.

### 📊 Algorithmic Complexity

\(V\) denotes the number of vertices and \(E\) denotes the number of edges using our adjacency-list representation.

> **Note:** Dijkstra and Prim use a linear array scan for minimum selection in this prototype, yielding \(O(V^2)\) time. With a binary heap, they achieve the standard \(O((V + E)\log V)\) and \(O(E \log V)\) bounds.

| Algorithm | Problem Solved / Key Condition | Implemented Time | Standard Heap Bound |
|:---|:---|:---:|:---:|
| **BFS** | Layer-by-layer traversal; unweighted shortest path | \(O(V + E)\) | \(O(V + E)\) |
| **DFS** | Depth-first traversal; components & cycle detection | \(O(V + E)\) | \(O(V + E)\) |
| **Dijkstra** | Single-source shortest paths (non-negative weights) | \(O(V^2)\) | \(O((V + E)\log V)\) |
| **Bellman-Ford** | Shortest paths with negative edges; negative cycle check | \(O(VE)\) | \(O(VE)\) |
| **Kruskal + Union-Find** | Minimum spanning tree of undirected weighted graph | \(O(E^2)\) (simple sort) | \(O(E \log E)\) |
| **Prim** | Minimum spanning tree grown from start vertex | \(O(V^2)\) | \(O(E \log V)\) |
| **Kahn Topological Sort** | Linear ordering of a DAG; detects directed cycles | \(O(V + E)\) | \(O(V + E)\) |
| **Bipartite BFS** | Two-coloring of an undirected graph | \(O(V + E)\) | \(O(V + E)\) |
| **Bridges & Articulation** | Critical edges and vertices via DFS low-link values | \(O(V + E)\) | \(O(V + E)\) |
| **Edmonds-Karp** | Maximum flow via BFS augmenting paths | \(O(V^3E)\) (capacity-matrix BFS) | \(O(VE^2)\) (adjacency-list BFS) |

---

## 🗂️ Project Directory Structure

```text
Vault-Heist-2.0/
├── assests/
│   ├── backk.png              # Main menu background
│   ├── Heist.jpg              # Campaign map background
│   ├── back1.jpg              # Gameplay screen background
│   └── backk.ogg              # Looping background music
├── Graph.h / Graph.cpp        # Core vertex, edge, and adjacency-list model
├── UnionFind.h                # Disjoint Set Union (path compression + rank)
├── GraphAlgorithms.h / .cpp   # All 10 pure C++ graph algorithms
├── Validator.h                # Independent correctness & invariant checker (called by LevelManager at mission end)
├── ScoreManager.h             # Heat budget formula and 0–3 star evaluator
├── LevelManager.h             # 10 predefined city graphs & interactive level logic
├── Renderer.h                 # SFML graph rendering, state colors, and click hitboxes
├── StatePanel.h               # Live side panel (queue, stack, distances, MST, flow)
├── UIManager.h                 # Main Menu, 5-Act Campaign Map, and Result View
├── main.cpp                   # SFML window loop, audio, input routing, and ESC navigation
├── tests_extended.cpp         # Headless test suite (no SFML): g++ -std=c++17 tests_extended.cpp Graph.cpp GraphAlgorithms.cpp
└── README.md                  # Project documentation and setup guide
```

---

## 🛠️ Getting Started

### Prerequisites

- **Operating System:** Windows 10/11 (loads `C:/Windows/Fonts/arial.ttf` with fallback to `assets/arial.ttf`)
- **Compiler:** Visual Studio 2022 (MSVC) with C++17 support
- **Graphics & Audio Library:** SFML 2.x (64-bit)

### Setup in Visual Studio

1. Clone the repository and open the `.sln` file in Visual Studio 2022 (x64).
2. Configure the project properties:
   - **C/C++ → General → Additional Include Directories:** Add `<SFML_PATH>/include`.
   - **Linker → General → Additional Library Directories:** Add `<SFML_PATH>/lib`.
   - **Linker → Input → Additional Dependencies (Debug):**

     ```text
     sfml-graphics-d.lib
     sfml-window-d.lib
     sfml-system-d.lib
     sfml-audio-d.lib
     ```

     *(Use non-`-d` `.lib` files for Release builds.)*

3. Copy the SFML DLLs (`sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`, `sfml-audio-2.dll`, `openal32.dll`, or `-d-2.dll` for Debug) into your output directory (`x64/Debug/`).
4. Ensure the `assests/` folder is in your project working directory.
5. Press **Ctrl + Shift + B** to build and **F5** to run.

---

## 🎮 Controls

| Input | Action |
|:---|:---|
| **Left Mouse Click** | Select menu options, campaign missions, graph vertices, and mission decision buttons |
| **RUN** | Execute the current level's algorithm to completion |
| **STEP** | Advance one meaningful algorithm step |
| **RESTART** | Reset the current mission, graph state, and mistake counter |
| **COMPLETE** | Manually submit and evaluate the current mission |
| **ESC** | Return to the previous screen (Gameplay / Result → Campaign Map → Main Menu) |

---

## 📜 Academic Integrity & License

This project was developed for academic purposes as part of the **CS2001 Data Structures & Algorithms coursework (Deliverable 02)** at **FAST-NU Islamabad**.

All graph structures, algorithms, validation routines, and gameplay logic were implemented from scratch by the authors.

---

<div align="center">

**Made with 🗝️, C++, and SFML by Zubair Ashraf & Abdullah Saqib**

**FAST-NU Islamabad — CS2001 DSA Deliverable 02**

⭐ If you found this project helpful, feel free to star the repository!

</div>
