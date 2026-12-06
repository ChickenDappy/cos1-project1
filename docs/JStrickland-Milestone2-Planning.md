> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
→ Tactical Fleet Command

**What does your program currently do? (1–3 sentences)**
→ Tactical Fleet Command is a C++ console turn-based space tactics game set on a 10x10 sector grid. Entering Milestone 2, it renders the main menu, initializes the grid with sample asteroids (`#`), and spawns starter player (`P`) and enemy (`E`) ships. This milestone expands it into a playable combat prototype with ship movement, weapon targeting, basic enemy AI, and win/loss detection.

---
## 🔍 Current Progress Check  
  
**What is working right now?**
→ The core four-class architecture (`GameManager`, `SectorGrid`, `Ship`, `WeaponSystem`), 10x10 grid rendering with `A–J` and `1–10` labels, main menu navigation, starter ship spawning, and reusable `try`/`catch` integer validation (`GetValidatedInt`).

**What is NOT working or incomplete?**
→ Ships cannot yet attack each other, resolve shield-before-hull damage, or be cleaned up when destroyed. Enemy ships have no AI behavior, there is no win/loss detection to end a battle, and movement prompts still rely on raw `0–9` coordinates instead of matching the board labels.

**What feels confusing or messy in your code?**
→ The board displays `A–J` across the top and `1–10` down the side, which clashes with internal `0–9` array indices when asking the player for coordinates. Repeated prompts and invalid inputs also push the map off the top of the console, forcing the player to scroll up to check ship positions.

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
→ Turn-Based Movement & Weapon Combat Resolution

**What does this feature do?**
→ Lets players select a ship, move within its Manhattan distance range while checking for asteroid (`#`) and ship collisions, or fire its equipped `WeaponSystem` at enemy ships within weapon range. Damage drains shields before hull HP, and destroyed ships are safely freed from memory and removed from the active fleet.

**Why is this feature important?**
→ It turns the static grid preview from Milestone 1 into an actual interactive game loop with meaningful tactical decisions.

---
### Feature 2  
**Name:**   
→ Basic Enemy AI

**What does this feature do?**
→ After the player completes their turn, each surviving enemy ship locates the nearest player ship. If the player is within weapon range, the enemy opens fire; otherwise, it advances step-by-step (up to its move range) along open tiles while navigating around asteroids and occupied spaces.

**Why is this feature important?**
→ Without an active opponent, the player has no threat or reason to position ships strategically around obstacles.
  
---
  
### Feature 3 (optional)  
**Name:**  

→ Win/Loss Detection & End-of-Battle Summary

**What does this feature do?**
→ Checks after both the player and enemy phases whether either faction has any surviving ships. If all enemy ships or all player ships are destroyed, it displays a Victory or Defeat banner with the turn count and returns cleanly to the main menu.

**Why is this feature important?**
→ It closes the core gameplay loop cleanly so players can finish a match and start a new campaign without restarting the executable.  

---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**
→ No new classes are needed for Milestone 2. The existing four-class structure (`GameManager`, `SectorGrid`, `Ship`, `WeaponSystem`) handles all core combat and AI logic cleanly.

**Will you modify any existing classes? How?**
→
* **`Ship` (`Ship.h` / `Ship.cpp`):** Add `const WeaponSystem& GetWeapon() const` so `GameManager` can inspect weapon name, damage, and range without breaking encapsulation.
* **`SectorGrid` (`SectorGrid.h` / `SectorGrid.cpp`):** Remove duplicate `GetTile()` definitions and route bounds checks cleanly through `IsValidPosition()`.
* **`GameManager` (`GameManager.h` / `GameManager.cpp`):** Add `currentTurn` and `lastMessage` state tracking, `RenderBattlefield()` for HUD refreshes, `GetValidatedCoordinate()` and `FormatCoord()` for `A–J` / `1–10` input, combat helpers (`HandlePlayerAttack`, `FireWeapon`, `RemoveDestroyedShips`), enemy AI (`HandleEnemyTurn`, `FindNearestPlayerShip`), and outcome checks (`HasLivingShips`, `CheckBattleOutcome`).

**What data structures will you use (vectors, 2D vectors, etc.)?**
→ A 2D `std::vector<std::vector<char>>` inside `SectorGrid` for the 10x10 tactical map, a `std::vector<Ship*>` in `GameManager` to manage heap-allocated ships, and temporary `std::vector<Ship*>` lists during turns to filter living player ships, enemy ships, and in-range targets safely.  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. Program starts → Displays the Main Menu (`New Campaign`, `Load Game`, `How to Play`, `Exit`) with validated input.
2. User chooses → Selects `1. New Campaign`, which spawns starter ships (`USS Vanguard` and `Raider-01`) and enters `RunBattleLoop()`.
3. Program responds → Clears the console, syncs and renders the 10x10 tactical grid, displays fleet status and the `[STATUS]` log, and prompts the player to select a ship and issue an order (Move via `A–J`/`1–10` coordinate, Fire Weapon, Skip Turn, Choose Different Ship, or Retreat).
4. Loop/next step → Checks for Victory/Defeat, runs `HandleEnemyTurn()` so enemy ships fire or advance, checks Victory/Defeat again, increments `currentTurn`, and repeats until one fleet is destroyed or the player retreats to the main menu.
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
- Clearer prompts:   
→ Replaced raw `0–9` X/Y prompts with `A–J` / `1–10` coordinate input (e.g., `B4`, `J10`, case-insensitive) that matches the rendered map labels, and added weapon damage, range, and movement limits directly into the status readout and orders menu.
  
- Better error handling:   
→ Implemented reusable `std::getline` + `std::stoi` validation inside `try`/`catch` blocks for both `GetValidatedInt()` and `GetValidatedCoordinate()` (avoiding `cin.clear()`/`cin.ignore()`), catching letters, symbols, empty strings, trailing characters, and out-of-range values without causing infinite loops. 
  
- Improved menu/navigation:   
→ Added `RenderBattlefield()` (`system("cls")` + persistent `[STATUS]` banner) so the map stays pinned to the top of the screen on every prompt instead of scrolling away. Also added cancel options (`C` to cancel a move, `0` to cancel an attack, and `4. Choose Different Ship`) so players aren't locked into a misclick. 
  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
→ Safely deleting destroyed heap-allocated `Ship*` pointers from `std::vector<Ship*>` without invalidating iterators mid-loop, keeping `A–J`/`1–10` coordinates synced with `0–9` grid indices, and making sure enemy AI steps around asteroids without getting stuck or stacking on occupied tiles.   
  
**What is your plan if you get stuck?**   
→ Break each feature into small testable commits on the `dev` branch, verify edge cases (invalid inputs, out-of-range attacks, asteroid collisions) immediately after building, review the Day 3 lecture fo 
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
→ Writing rock-solid `try`/`catch` input validation and managing dynamic `Ship*` memory safely so I can explain and modify every part of the codebase independently when Week 3 begins.
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
→ Revisit the Day 3 lecture, test every menu and coordinate prompt with deliberately bad input (letters, symbols, negative numbers, out-of-bounds values), and trace through `RemoveDestroyedShips()` and `GameManager` state transitions step by step.
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
  
- [x] Upgrade player turn loop with `A–J`/`1–10` coordinate validation, cancel options, and auto-refreshing tactical HUD
- [x] Implement `WeaponSystem` targeting, shield-before-hull damage resolution, and safe destroyed ship cleanup
- [x] Implement basic enemy AI (attack in range, otherwise advance toward nearest player ship avoiding obstacles)
- [x] Implement Win/Loss detection and end-of-battle summary screen
- [x] Test all menus and combat prompts against invalid/unexpected inputs
  
---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [x] Do I know what I’m building this week?   
- [x] Do I know where to start?   
- [x] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> Plan it now… or debug it later.