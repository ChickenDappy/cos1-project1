# Changelog

All notable changes to **Tactical Fleet Command** are documented in this file.

### Added
- **Mid-Campaign Save & Load:** Implemented `SaveBattleState()` and `LoadBattleState()` using the pipe-delimited `TFC_SAVE_V1` format (`WAVE`, `TURN`, `SHIPS`) saved to `savegame.txt`, with `try`/`catch` error handling and validation for header, field counts, strict integers (`ParseStrictInt()`), ship count bounds (2–20), team flags, non-empty names, grid bounds, tile overlaps, hull HP (`> 0`), and shields (`>= 0`).
- **Wave-Specific Asteroid Layouts:** Added distinct asteroid formations in `SyncGrid()` while keeping spawn lanes `A–B` and `I–J` clear:
  - **Wave 1 (Scattered Belt):** 8 asteroids (center cover and flank lanes)
  - **Wave 2 (Twin Ridges):** 10 asteroids (center gap and outer flanks)
  - **Wave 3 (Debris Field):** 12 asteroids (tight tactical corridors)
- **Color-Coded `[COMBAT LOG]`:** Updated `RenderBattlefield()` to color log lines by category using `ConsoleColor` (Red for `[ENEMY]`, Yellow for rejected moves/warnings/cancellations/errors, Green for wave clears, destructions, and save/load confirmations, Cyan for standard player actions).
- **Detailed Damage Breakdown:** Updated `FireWeapon()` to snapshot shields and hull before `TakeDamage()` and report actual damage dealt, shield vs. hull loss, and damage mitigated by ship passives.
- **Battle Summary & Wave Transition Screens:** Added `enemiesDestroyed`, `totalDamageDealt`, and `totalDamageTaken` counters to `GameManager` (reset on new campaign and successful save load). Updated `CheckBattleOutcome()` with a Wave Cleared screen showing per-ship `+25` shield recharges and incoming sector details, plus formatted Victory and Defeat battle summaries.
- **Final Documentation:** Added `docs/Milestone4.md` summarizing final features, refactors, bug fixes, usability updates, and testing.

### Changed
- **`InputUtils` Extraction:** Refactored `GetValidatedInt()`, `GetValidatedCoordinate()`, and `FormatCoord()` out of `GameManager` into a standalone `InputUtils` namespace (`InputUtils.h` and `InputUtils.cpp`), removing `<cctype>` from `GameManager.cpp`.
- **Atomic Save Loading:** `LoadBattleState()` now populates a temporary `std::vector<Ship*>` and commits via `std::move` only after every validation check passes, freeing allocated ships inside the `catch` block on failure so the active game state is never corrupted.
- **How to Play & Instructions:** Updated `ShowHowToPlay()` to describe `I/D/C` player ships, `i/d/c` enemy ships, `#` asteroids, `X` movement cancellation, and Save Battle (option `5`).
- **`README.md`:** Updated the ASCII preview to match the live HUD and Wave 1 layout, added Visual Studio `.slnx` build/run instructions, documented controls and save behavior, added a `[!TIP]` callout for `X` cancellation, embedded the gameplay screenshot, and added the Final Project Stand-Up.

### Fixed
- **Loaded Save State Overwrite:** Moved `currentTurn = 1` and the initial Wave 1 `lastMessage` reset out of `RunBattleLoop()` into `StartNewCampaign()` so loading a saved battle preserves its exact turn count and status message.
- **Wave-Transition Enemy Ambush:** Added a `waveBeforePlayer` check in `RunBattleLoop()` to skip `HandleEnemyTurn()` immediately after clearing Wave 1 or Wave 2 instead of letting the newly spawned wave attack right away.
- **Cross-Map Ship Displacement:** Replaced the `FindOpenSpawnTile()` fallback inside `SyncGrid()` with a nearest-neighbor Manhattan-radius search so ships overlapping a newly generated wave asteroid nudge to the closest open, unoccupied tile instead of jumping to the enemy spawn side.
- **Outdated Enemy Legend:** Replaced the outdated `(E)` enemy symbol reference in `ShowHowToPlay()` with `(i/d/c)`.

### Testing
- Completed full Week 4 edge-case and Wave 1–3 campaign pass: verified invalid menu/target/coordinate inputs, `X` and attack cancellations, missing and corrupted `savegame.txt` files, mid-battle save/load persistence, asteroid-overlap nudging, wave-transition shield recharges and ambush skipping, Victory/Defeat summaries, retreat/new-campaign resets, and clean exit handling.

## [Milestone 3]

### Added
- Distinct ship classes (`Interceptor`, `Destroyer`, `Cruiser`) with unique map symbols (`I/D/C` for player, `i/d/c` for enemy), stats, weapons, and passive abilities.
- 3-wave escalating campaign system (`SpawnEnemyWave`, `FindOpenSpawnTile`) with automatic `+25` shield recharge for surviving player ships between waves.
- `ConsoleColor` utility (`ConsoleColor.h` / `ConsoleColor.cpp`) isolating Windows console API calls, color-coded `SectorGrid` rendering, and an upgraded Tactical HUD separating Player and Enemy fleets with dynamic hull-health colors.
- Breadth-First Search (`CalculatePathDistance`) pathfinding in `TryMoveShip()` so ships must route around asteroids and occupied tiles.

### Changed
- Refactored `GameManager` by extracting `GetLivingShips()` and `MoveEnemyTowardTarget()` helper functions to remove redundant ship-filtering loops and simplify `HandleEnemyTurn()`.
- Updated the movement cancel input from `C` to `X` to avoid confusion with column `C` and the Cruiser (`C`) ship symbol.
- Verified Day 5 `try`/`catch` input validation with processed-character tracking across menu and coordinate prompts.

### Fixed
- Prevented ships from clipping over asteroids or other ships during movement when straight-line Manhattan distance was within range.

## [Milestone 2]

### Added
- Core turn-based battle loop (`RunBattleLoop`, `HandlePlayerTurn`, `HandleEnemyTurn`) with turn tracking and combat status messages.
- Grid movement and coordinate system (`TryMoveShip`, `CalculateDistance`, `IsTileOccupied`, `GetValidatedCoordinate`, `FormatCoord`).
- Combat system (`HandlePlayerAttack`, `FireWeapon`, `RemoveDestroyedShips`) with weapon range, damage calculation against shields and hull HP, and ship destruction handling.
- Enemy AI targeting (`FindNearestPlayerShip`) allowing enemy ships to advance toward the closest player ship and fire when in range.
- Win/loss condition detection (`HasLivingShips`, `CheckBattleOutcome`) with Victory and Defeat end screens.
- Reusable `std::getline` and `try`/`catch` integer input validation (`GetValidatedInt`).

### Changed
- Connected player ship selection, action orders (Move, Fire, Skip, Switch Ship, Retreat), and enemy responses into a complete playable loop.

## [Milestone 1]

### Added
- Initial C++ project setup and GitHub repository workflow (`main` and `dev` branches, `/dev` and `/docs` folders, Project board).
- Core class architecture: `GameManager`, `SectorGrid` (10x10 coordinate grid with asteroids `#` and open space `.`), and base `Ship` class.
- Main menu navigation (`ShowMainMenu`, `ShowHowToPlay`, `StartNewCampaign`) and initial fleet spawning.
- Battlefield and fleet rendering (`SyncGrid`, `RenderBattlefield`, `DisplayFleetStatus`) plus dynamic memory cleanup (`ClearShips` and destructor).