# Clone-save economy (Phase 0 note)

Design lock: saves are **nanite recordings / clones**, not full world rewinds.

## Two persistence layers

1. **World Delta** (`UWorldDeltaSaveSubsystem`) — parcels, structure state, faction/world flags. **Only moves forward** across death.
2. **Clone Bank** (`UCloneBankSubsystem`) — player snapshots (nanite load, Soma buff, …) + backups.

Death path: flush/keep World Delta at death moment → restore selected clone onto that world.

## Proposed numbers (user lock pending)

| Knob | Proposed | Code default |
|------|----------|--------------|
| Record cost | **10%** of current nanite load | `RecordCostPercent = 10` |
| Backup slots | **3** rotatable | `MaxBackupSlots = 3` |
| Rotate fee | free / small | free in stub |

## Skill loop

- Record often → safer, but nanites bleed into save sink → weaker Soma/drones.
- Skip recording → keep power for combat → bigger loss window on death while world stays forward.
- Better play → fewer recordings → lower save-tax.

## Phase 0 controls

- **F5** / `RecordClone` → `TryRecordClone` (tax + flush delta).
- `RestoreLatestClone` available on subsystem for death stub / debug.
- Demo parcel id: `SS_Foothold_SafehouseAdjacent`.
