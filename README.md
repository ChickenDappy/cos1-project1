# 🚀 Welcome to Project & Portfolio!

# Project & Portfolio 1

Jared Strickland

Hello my name is Jared. I am a student from Maryland. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.


## Gameplay Preview

```
========================================================
   TACTICAL FLEET COMMAND  |  WAVE 1/3  |  TURN 1
========================================================

    A B C D E F G H I J
 1  . . . . . . . . . .
 2  . . . . # # . . . .
 3  . I . . . . . . i .
 4  . . . . . . . . . .
 5  . . . # # . . . . .
 6  . D . . . # # . . .
 7  . . . . . . . . . .
 8  . . . . . . . . i .
 9  . C . . # # . . . .
10  . . . . . . . . . .

Legend: I/D/C = Player | i/d/c = Enemy | # = Asteroid | . = Open Space

--- PLAYER FLEET ---
  [I] USS Dart (Interceptor) @ B3 | Hull: 60 | Shields: 30 | Mov: 5 | Pulse Blasters (15 dmg, rng 2)
      Passive: Evasive Thrusters (-3 dmg)
  [D] USS Vanguard (Destroyer) @ B6 | Hull: 100 | Shields: 50 | Mov: 3 | Laser Cannon (25 dmg, rng 4)
      Passive: Adaptive Shields (-4 dmg while shielded)
  [C] USS Titan (Cruiser) @ B9 | Hull: 140 | Shields: 70 | Mov: 2 | Plasma Railgun (35 dmg, rng 5)
      Passive: Reinforced Hull (-5 hull dmg)

--- ENEMY FLEET ---
  [i] Raider-01 (Interceptor) @ I3 | Hull: 60 | Shields: 30 | Mov: 5 | Pulse Blasters (15 dmg, rng 2)
      Passive: Evasive Thrusters (-3 dmg)
  [i] Raider-02 (Interceptor) @ I8 | Hull: 60 | Shields: 30 | Mov: 5 | Pulse Blasters (15 dmg, rng 2)
      Passive: Evasive Thrusters (-3 dmg)

[COMBAT LOG]
Wave 1/3 detected: Enemy Recon Patrol incoming!

--- SELECT SHIP ---
1. USS Dart at B3
2. USS Vanguard at B6
3. USS Titan at B9
Choose a ship: _
```

*Each wave deploys a distinct asteroid field (Wave 1: Scattered Belt, Wave 2: Twin Ridges, Wave 3: Debris Field) that shapes BFS pathfinding and combat positioning.*

## Build & Run Instructions

### Prerequisites
- **OS:** Windows 10 or Windows 11 (uses the Windows Console API via `ConsoleColor`)
- **IDE:** Visual Studio 2022 (17.10+) or newer with the **Desktop development with C++** workload installed (required for `.slnx` solution support)
- **Compiler:** MSVC supporting C++17 or later

### Build & Run in Visual Studio
1. Clone the repository:
   ```bash
   git clone [https://github.com/ChickenDappy/cos1-project1.git](https://github.com/ChickenDappy/cos1-project1.git)
   cd cos1-project1
   ```
2. Open `Tactical Fleet Command.slnx` in Visual Studio.
3. Set the configuration to **Debug** (or **Release**) and platform to **x64** (or **x86**).
4. Build with **`Ctrl + Shift + B`** (**Build → Build Solution**).
5. Run with **`Ctrl + F5`** (Start Without Debugging) or **`F5`** (Start Debugging).

### Controls & Save Data
- **Menus:** Enter the number for your choice and press **Enter**.
- **Movement:** Enter a sector coordinate from `A1` to `J10` (e.g., `B4`, `J10`), or enter `X` to cancel.
- **Orders Menu:** Move Ship (`1`), Fire Weapon (`2`), Skip Turn (`3`), Choose Different Ship (`4`), Save Battle (`5`), or Retreat to Main Menu (`6`).
- **Save / Load:** Choosing **Save Battle** writes the active wave, turn, and fleet state to `savegame.txt`. Select **Load Saved Battle** from the Main Menu to resume. Missing or corrupted save files are caught and reported safely without crashing.

## 📢 &nbsp; Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week
<br>
🌵 Challenges - What problems did I have & how I'm addressing them
<br>
🏆 Accomplishments - What is something I "leveled up" on this week
<br>
🔮 Next Steps - What I plan to prioritize and do next

<br>

### Week 1

⚙️ Overview This past week, I finalized my project concept (Tactical Fleet Command), set up my public GitHub repository and Project board, and built the Milestone 1 foundation in Visual Studio on my dev branch. I created cleanly separated .h and .cpp files for my four core classes (WeaponSystem, Ship, SectorGrid, and GameManager), implemented a 10x10 2D std::vector ASCII grid renderer, and built a persistent main menu with std::getline and try/catch input validation. 
###
🌵 Challenges My main challenges were keeping the project scope realistic for a four-week timeline and adjusting to strict input validation without relying on cin.ignore() or cin.clear(). I addressed the scope issue by breaking all four milestones into small, manageable GitHub Issues upfront so I can stay focused on one step at a time. For validation, I built a reusable GetValidatedInt() function using std::getline and std::stoi inside a try/catch block and tested it against letters, empty entries, and out-of-range numbers. 
###
🏆 Accomplishments I leveled up my project planning and multi-file C++ architecture. Instead of diving straight into code and letting main.cpp get messy, I mapped out clear class responsibilities, maintained a steady commit history on my dev branch, and ended Week 1 with a compiling, navigable console application that safely manages dynamic Ship* pointers in its destructor. 
###
🔮 Next Steps Next week (Milestone 2), I will prioritize building the core gameplay loop: * Implementing the Player Turn (selecting ships, moving within range, and blocking movement into asteroids or occupied tiles). * Wiring up WeaponSystem combat (checking firing range, applying damage to shields before hull HP, and removing destroyed ships). * Building basic Enemy AI and win/loss detection so a full skirmish can be played from start to finish.
### Week 2

### Overview
This week I expanded Tactical Fleet Command from a static Milestone 1 grid into a playable turn-based combat prototype. I implemented full ship movement with collision checks, weapon targeting and shield-before-hull damage resolution, basic enemy AI for advancing and attacking, win/loss detection, and a refreshed console HUD with `A–J` / `1–10` coordinate input.

### Challenges
Early on, I ran into mismatched coordinates between the rendered `A–J` / `1–10` grid and `0–9` array indices, as well as console clutter that forced scrolling back up to see the map after invalid inputs. I also tracked down a few syntax/header mismatches when expanding `GameManager`. I resolved these by building `FormatCoord()` and `GetValidatedCoordinate()` using `std::getline` with `try`/`catch` validation and adding a `RenderBattlefield()` helper that pins the board and a `[STATUS]` log to the top of the screen.

### Accomplishments
I leveled up my input validation by moving completely away from `cin.clear()`/`cin.ignore()` to a reusable `try`/`catch` pattern that handles letters, symbols, and out-of-range values without breaking the game loop. I also got comfortable managing heap-allocated `Ship*` pointers safely with iterator-based cleanup in `RemoveDestroyedShips()`.

### Next Steps
Before Week 3 begins, I will review every class and method in detail so I can explain and modify the codebase independently without vibe coding. My next development priorities are adding multiple ship classes/types using inheritance, expanding fleet sizes, and preparing the data structure for save/load support in Milestone 4.

### Week 3


### Overview
This week I completed Milestone 3 for Tactical Fleet Command, expanding the game with distinct ship classes, a 3-wave escalating campaign system with between-wave shield recovery, a color-coded Tactical HUD, and a refactoring and edge-case testing pass across `GameManager`.

### Improvements
- Implemented the 3-wave campaign loop (`SpawnEnemyWave`, `FindOpenSpawnTile`) with a `+25` shield recharge for surviving player ships between waves.
- Built a `ConsoleColor` utility to color-code `SectorGrid` and split `DisplayFleetStatus()` into Player and Enemy fleets with dynamic hull-health colors.
- Refactored `GameManager` by extracting `GetLivingShips()` and `MoveEnemyTowardTarget()` to remove duplicated loops and simplify `HandleEnemyTurn()`.
- Added BFS pathfinding (`CalculatePathDistance`) to `TryMoveShip()` so ships route around asteroids and occupied tiles, and changed the move-cancel key from `C` to `X`.

### Challenges
- Earlier movement validation relied on Manhattan distance, allowing ships to clip over asteroids and other ships. Switching to a BFS step-count check fixed the clipping and made blocked routes report accurately.
- Keeping `GameManager` maintainable as wave logic, HUD rendering, and AI grew together. Breaking the refactor into smaller, focused commits kept every change easy to test.

### Accomplishments
- Leveled up on modular C++ refactoring and graph-based grid movement (BFS) while keeping platform-specific Windows console code isolated from core game classes.
- Applied peer feedback to plan cleaner separation of concerns (moving reusable input/formatting helpers into a utility namespace and decoupling AI/pathfinding as the project grows).

### Next Steps
For Week 4, I plan to decouple input/formatting and pathfinding utilities based on this week's feedback, run final balance and edge-case tests across all three waves (including boxed-in AI scenarios), and prepare the project for final submission.

### Week 4

## Final Project Stand-Up

### Overview
This week I wrapped up Tactical Fleet Command. I finished Save and Load using a pipe-delimited `TFC_SAVE_V1` format with `try`/`catch` validation, upgraded `SyncGrid()` to wave-specific asteroid fields (Scattered Belt, Twin Ridges, Debris Field) with spawn safety between waves, updated the root `README.md` with an ASCII preview, gameplay screenshot, and Visual Studio `.slnx` build steps, and moved input validation and coordinate formatting into an `InputUtils` namespace. I also polished combat feedback with color-coded `[COMBAT LOG]` lines, detailed shield/hull/mitigation damage reporting, wave-transition screens, and Victory/Defeat battle summaries (`#22`).

### Project Wrap-Up
While integrating Save/Load and running final Wave 1–3 testing, I caught and fixed three bugs: `RunBattleLoop()` resetting `currentTurn` and `lastMessage` on loaded saves (moved into `StartNewCampaign()`), newly spawned waves getting an immediate ambush turn after a wave clear, and `SyncGrid()` pushing displaced ships toward the enemy side instead of nudging to the nearest open tile. I also updated `ShowHowToPlay()` to match the live symbols (`I/D/C`, `i/d/c`, `#`), verified edge-case inputs and corrupted save files, and documented final changes in `docs/Milestone4.md`.

### Challenges
Making sure corrupted save files could never leak memory or overwrite an active game took the most care. I solved that by loading into a temporary vector, validating the header, strict integers, bounds, and overlaps, and deleting temporary ships in the `catch` block before committing with `std::move`. Catching subtle wave-transition issues (ambush turns and asteroid nudging) during end-to-end testing also took careful tracing across `SyncGrid()` and `RunBattleLoop()`.

### Biggest Takeaway
Splitting code into focused modules like `ConsoleColor`, `InputUtils`, `SectorGrid`, `GameManager`, and `Ship` subclasses makes debugging far easier than packing everything into one class. Pairing object-oriented design with defensive input and file validation saved a lot of time.

### Future Development
Going forward, I would upgrade `MoveEnemyTowardTarget()` to use BFS pathfinding instead of greedy Manhattan distance so enemies navigate around asteroid ridges smarter, add procedural asteroid maps saved directly in the file, support multiple save slots, and migrate raw `Ship*` pointers to `std::unique_ptr`.
