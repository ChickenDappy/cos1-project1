# Milestone 3 — Tactical Fleet Command

## Features Added
- **Distinct Ship Classes:** Implemented `Interceptor`, `Destroyer`, and `Cruiser` subclasses with unique map symbols (`I/D/C` for player, `i/d/c` for enemy), stats, weapons, and passive abilities.
- **3-Wave Escalating Campaign:** Added `SpawnEnemyWave()` and `FindOpenSpawnTile()` in `GameManager` so clearing a wave advances the campaign up to Wave 3 and automatically recharges surviving player ships' shields by `+25`.
- **Console Colors & Tactical HUD:** Created a standalone `ConsoleColor` utility (`ConsoleColor.h` / `ConsoleColor.cpp`) isolating `<windows.h>` calls, color-coded `SectorGrid::Render()` by tile type, and upgraded `DisplayFleetStatus()` to split Player and Enemy fleets with dynamic hull-health colors (green, yellow, red).
- **BFS Pathfinding for Movement:** Added `CalculatePathDistance()` using Breadth-First Search so `TryMoveShip()` counts actual route steps around asteroids and occupied tiles instead of allowing ships to clip over obstacles via Manhattan distance.

## System Design Updates
- **Isolated Platform Dependencies:** Placed all Windows console API calls inside the `ConsoleColor` namespace's `.cpp` file so `<windows.h>` macros never leak into game logic headers.
- **Centralized Living-Ship Queries:** Standardized how `GameManager` retrieves active ships per team instead of manually filtering `ships` across multiple combat and turn functions.
- **Clearer Input Controls:** Changed the movement cancel key from `C` to `X` to prevent input ambiguity with grid column `C` and the Cruiser (`C`) ship symbol.

## Refactoring Improvements
- **Extracted `GetLivingShips(bool playerTeam)`:** Replaced duplicated ship-filtering loops across `HasLivingShips()`, `FindNearestPlayerShip()`, `HandlePlayerAttack()`, `HandlePlayerTurn()`, `HandleEnemyTurn()`, and `CheckBattleOutcome()`.
- **Extracted `MoveEnemyTowardTarget(Ship* enemy, const Ship* target)`:** Pulled multi-step enemy pathing logic out of `HandleEnemyTurn()` so the turn loop reads cleanly and separates high-level AI decisions (attack vs. advance vs. hold) from step-by-step tile movement.

## Input Validation Improvements
- Verified menu and coordinate prompts use `std::getline` with `try`/`catch` and processed-character tracking to reject partially valid inputs (such as `2abc`, decimals, out-of-range values, and blank entries) without using `cin.clear()` or `cin.ignore()`.
- Tested edge cases including asteroid detours, boxed-in routes, invalid coordinates (`Z9`, `A0`, `A11`), and canceling movement with `X`.