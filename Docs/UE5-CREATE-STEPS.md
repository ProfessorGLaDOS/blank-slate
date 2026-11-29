# Unreal Engine 5.5 — Create / Open Steps

This cloud VM **cannot install or run** Unreal Editor (no Epic Launcher / UE toolchain). The repo is a complete C++ scaffold you open on a PC with UE 5.5.

## Option A — Open this repo directly (preferred)

1. Install **Unreal Engine 5.5** via Epic Games Launcher (Windows recommended for DX12 target).
2. Clone this repository.
3. Right-click `GoneWrong.uproject` → **Generate Visual Studio project files**.
4. Double-click `GoneWrong.uproject`. If prompted to rebuild modules, accept.
5. First compile of `GoneWrong` + `GoneWrongEditor` may take several minutes.
6. Create World Partition map:
   - **File → New Level → Open World**
   - Save as `/Game/Maps/Chicago_Greybox_P`
7. Project Settings → Maps & Modes:
   - Editor Startup Map / Game Default Map → `Chicago_Greybox_P`
   - Default GameMode → `GoneWrongGameMode`
8. Press **Play**. Greybox auto-builds if no `ChicagoGreyboxWorld` is placed.
9. Optional: **Tools → Gone Wrong: Build Chicago Greybox**.

### World Partition tips (Chicago)

- Align streaming grid to ~8000 cm (greybox `BlockSizeCm`) or 12800 cm multiples.
- Keep South Side Foothold cells near-resident early.
- Loop / Medical stubs as separate cells so heavy AI only loads when approached.
- Do **not** enable full Chaos Geometry Collections on towers — static shells only in Phase 0.

## Option B — Fresh blank project then drop sources

If `.uproject` association fails:

1. Epic Launcher → UE 5.5 → **New Project → Games → Blank → C++** → name `GoneWrong`.
2. Close editor. Copy from this repo into the new project:
   - `Source/GoneWrong/**`
   - `Source/GoneWrongEditor/**`
   - `Source/*.Target.cs`
   - `Config/*` (merge carefully)
   - `Docs/`, `Content/README.md`, root `README.md`
3. Ensure `.uproject` Modules list includes `GoneWrong` and `GoneWrongEditor` (see repo `GoneWrong.uproject`).
4. Regenerate project files and open.

## Verify Phase 0 stubs

| Feature | How to check |
|---------|----------------|
| Third-person move/look | WASD + mouse |
| Knife / gun / grenade | Keys `1` / `2` / `3`, LMB fire |
| Dumb undead | Chase + melee in foothold / Loop / Medical |
| Nanite Soma buff | Walk into glowing cube pickup; knife damage rises |
| World Delta | Advance parcel via `AParcelActor::AdvanceTowardFortified`, press F5 to record (also flushes delta to `Saved/SaveGames/WorldDelta_Phase0.gwd`) |
| Clone tax | F5 spends 10% nanite load; log confirms recording |

## Engine version

`EngineAssociation` is **5.5**. For 5.4, change association and `IncludeOrderVersion` in `*.Target.cs` to match.
