# Milestone 4 — Final Development Summary

**Project:** Tactical Fleet Command  
**Repository:** `ChickenDappy/cos1-project1`

## Final Features Added
- **Mid-Campaign Save & Load (`TFC_SAVE_V1`):** Added `SaveBattleState()` and `LoadBattleState()` using a pipe-delimited format (`WAVE`, `TURN`, `SHIPS`) written to `savegame.txt`. Save loading validates the file header, field counts, strict integers via `ParseStrictInt()`, ship count bounds (2–20), team flags, non-empty names, grid boundaries, tile overlaps, hull HP (`> 0`), and shields (`>= 0`) inside a `try`/`catch` block before committing state.
- **Wave-Specific Asteroid Layouts:** Updated `SyncGrid()` with three distinct asteroid formations while keeping spawn lanes (`A–B` and `I–J`) clear:
  - **Wave 1 (Scattered Belt):** 8 asteroids (center cover and flank lanes)
  - **Wave 2 (Twin Ridges):** 10 asteroids (center gap and outer flanks)
  - **Wave 3 (Debris Field):** 12 asteroids (tight tactical corridors)
- **Combat Log Color-Coding:** Updated `RenderBattlefield()` to parse and color `[COMBAT LOG]` lines by category using `ConsoleColor` (Red for `[ENEMY]` actions, Yellow for rejected moves/warnings/cancellations/errors, Green for wave clears, destructions, and save/load confirmations, and Cyan for standard player actions).
- **Detailed Damage Breakdown:** Updated `FireWeapon()` to snapshot shields and hull before calling `TakeDamage()`, displaying actual damage dealt, shield vs. hull loss, and damage mitigated by ship passives.
- **Battle Tracking Counters & Summary Screens:** Added `enemiesDestroyed`, `totalDamageDealt`, and `totalDamageTaken` counters to `GameManager` (reset on new campaign and successful save load). Updated `CheckBattleOutcome()` to show a **Wave Cleared** transition screen with per-ship shield recharge gains (`+25` shields) and incoming sector details, plus formatted **Victory** and **Defeat** battle summaries listing waves cleared, turns, enemies destroyed, damage dealt/taken, and surviving ships.

## Refactoring Improvements
- **`InputUtils` Extraction:** Moved `GetValidatedInt()`, `GetValidatedCoordinate()`, and `FormatCoord()` out of `GameManager` into a dedicated `InputUtils` namespace (`InputUtils.h` and `InputUtils.cpp`), removing `<cctype>` from `GameManager.cpp` and simplifying class responsibilities.
- **Atomic Save-State Commits:** `LoadBattleState()` constructs ships inside a temporary `std::vector<Ship*>` and commits them with `std::move` only after every validation check passes. Any thrown exception cleans up temporary heap allocations inside the `catch` block without altering the active game state.

## Bug Fixes
- **Loaded Save State Overwrite:** Fixed an issue where `RunBattleLoop()` reset `currentTurn = 1` and `lastMessage` every time the battle loop began, overwriting data loaded by `LoadBattleState()`. Moved both resets into `StartNewCampaign()`.
- **Wave-Transition Enemy Ambush:** Fixed a turn-order bug where clearing Wave 1 or Wave 2 caused `RunBattleLoop()` to immediately call `HandleEnemyTurn()` on the newly spawned wave. Tracking `waveBeforePlayer` now skips the enemy turn whenever a wave transition occurs and increments the turn counter cleanly.
- **Cross-Map Ship Displacement:** Replaced the `FindOpenSpawnTile()` fallback inside `SyncGrid()` (which scanned right-side columns `x = 9` down to `5` for enemy spawning) with a nearest-neighbor Manhattan-radius search so ships overlapping a newly generated wave asteroid nudge to the closest open, unoccupied tile instead of jumping across the map.
- **Outdated Instructions Legend:** Updated `ShowHowToPlay()` to reference `(i/d/c)` enemy symbols instead of the outdated `(E)` symbol.

## Usability Updates
- **Expanded Instructions & Controls:** Updated `ShowHowToPlay()` to explain player/enemy symbols (`I/D/C`, `i/d/c`, `#`), `X` movement cancellation, and mid-battle saving via option `5`.
- **Wave Transition & End-of-Run Readability:** Added clear pauses and color-coded headers between waves and at Victory/Defeat so players can review shield recharges and campaign stats before continuing.
- **Updated `README.md`:** Aligned the ASCII preview with the live HUD and Wave 1 layout, added Visual Studio `.slnx` build/run instructions, documented controls and save behavior, added a GitHub `[!TIP]` callout for `X` cancellation, and embedded the final Stand-Up and gameplay screenshot.

## Testing Performed
- Verified invalid menu, target, and coordinate inputs (empty input, non-numeric/trailing characters, out-of-range values, `X` cancel, attack cancel, self/asteroid/occupied tiles, and paths beyond movement range).
- Verified missing and corrupted `savegame.txt` handling (bad header, malformed integers, out-of-bounds/overlapping coordinates, `hp <= 0`, missing team) alongside mid-battle Save/Load persistence and asteroid-overlap nudging.
- Tested full Waves 1–3 campaign progression to both Victory and Defeat, wave-transition shield recharge and ambush-skip behavior, retreat/new-campaign stat resets, and clean exit/EOF handling.