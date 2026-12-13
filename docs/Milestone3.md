# Milestone 2: Expanding Your Creation — Tactical Fleet Command

## Features Added This Week
* **Full Turn-Based Battle Loop (`RunBattleLoop`, `HandlePlayerTurn`):** Players can now select active ships, issue move/attack/skip/retreat orders, and progress through numbered turns.
* **Grid Movement & Collision Validation (`TryMoveShip`, `CalculateDistance`, `IsTileOccupied`):** Ships move using Manhattan distance checks against their movement range and are blocked from moving onto asteroids (`#`), out-of-bounds tiles, or tiles occupied by another ship.
* **Weapon System & Damage Resolution (`HandlePlayerAttack`, `FireWeapon`, `RemoveDestroyedShips`):** Players can target enemy ships within weapon range. Damage drains shields before hull HP, and destroyed ships are safely deleted from heap memory and removed from the active ship vector.
* **Basic Enemy AI (`HandleEnemyTurn`, `FindNearestPlayerShip`):** After the player's turn, surviving enemy ships fire if a player ship is in weapon range; otherwise, they advance step-by-step toward the nearest player ship while navigating around asteroids and occupied tiles.
* **Win/Loss Detection (`HasLivingShips`, `CheckBattleOutcome`):** The game checks after both the player and enemy phases and displays a Victory or Defeat summary with the turn count before returning cleanly to the main menu.

## Changes to Code Structure
* **`Ship` Class (`Ship.h` / `Ship.cpp`):** Added `const WeaponSystem& GetWeapon() const` so `GameManager` can read equipped weapon stats (name, damage, range) without breaking encapsulation.
* **`SectorGrid` Class (`SectorGrid.h` / `SectorGrid.cpp`):** Cleaned up duplicate `GetTile` definitions and aligned grid bounds checks through `IsValidPosition()`.
* **`GameManager` Class (`GameManager.h` / `GameManager.cpp`):**
  * Added `currentTurn` and `lastMessage` state members to support turn tracking and persistent combat/status feedback.
  * Added `GetValidatedCoordinate()` and `FormatCoord()` to decouple user-facing `A–J` / `1–10` coordinates from internal `0–9` 2D vector indices.
  * Added `RenderBattlefield()` to centralize screen clearing, grid syncing (`SyncGrid()`), status rendering, and fleet readouts.
  * Used iterator-based erasure in `RemoveDestroyedShips()` to free heap-allocated `Ship*` pointers without invalidating loop iteration.

## Usability Improvements
* **Human-Readable Grid Coordinates (`A–J`, `1–10`):** Replaced raw `0–9` X/Y prompts with coordinate input like `B4` or `J10` (case-insensitive) that matches the rendered board headers. Every fleet status readout and move rejection message also formats coordinates consistently.
* **Reusable `try`/`catch` Input Validation:** Both `GetValidatedInt()` and `GetValidatedCoordinate()` read full lines via `std::getline` and parse with `std::stoi` inside `try`/`catch` blocks, rejecting empty input, letters, symbols, trailing characters, and out-of-range values without infinite loops or `cin.clear()`/`cin.ignore()`.
* **Auto-Refreshing Tactical HUD (`RenderBattlefield`):** Added `system("cls")` redraws before every prompt paired with a `[STATUS]` banner so the battlefield stays pinned at the top of the console and players never have to scroll back up to see the map or read both player and enemy turn results.
* **Cancel & Back-Out Navigation:** Players can type `C` to cancel a move, enter `0` to cancel an attack, or pick **Choose Different Ship** from the orders menu without losing their turn.

## What Changed and Why
* **From Raw `0–9` Prompts to `A–J` / `1–10` Parsing:** The grid rendered `A–J` across the top and `1–10` down the side, so asking for `0–9` caused constant off-by-one confusion. Converting coordinates internally keeps the UI intuitive while keeping `SectorGrid` cleanly 0-indexed.
* **From Scrolling Console Output to a Pinned HUD:** During playtesting, repeated prompts and invalid inputs pushed the tactical map off the top of the terminal. Redrawing the board on each input and storing the latest combat/error log in `lastMessage` made the game much easier to read and test.
* **Iterator Cleanup for Destroyed Ships:** Deleting destroyed `Ship*` objects immediately in `RemoveDestroyedShips()` prevents memory leaks and stops destroyed ships from being targeted or rendered on subsequent turns.