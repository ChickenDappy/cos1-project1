# 🚀 Welcome to Project & Portfolio!

# Project & Portfolio 1

Jared Strickland

Hello my name is Jared. I am a student from Maryland. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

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

Stay tuned, this stand up is coming soon...

### Week 4

My final stand up...
