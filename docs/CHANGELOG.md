# Changelog

All notable changes to **Tactical Fleet Command** are documented in this file.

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