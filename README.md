# Gone Wrong

**PC / Unreal Engine 5.5** prototype — Chicago greybox **Phase 0**.

Nanite undead open world: stage in a **light** South Side foothold, strike **heavy** Loop / Medical stubs, harvest nanites, found a city-state later. Design docs live in the Project store (`city-layout.md`, `game-design-plan.md`).

## What this repo is

A C++ Unreal scaffold with:

| Piece | Status |
|-------|--------|
| UE5 project (`GoneWrong.uproject`) | Scaffolded |
| South Side 5×5 foothold + corridor + Loop/Medical stubs | Procedural greybox (`AChicagoGreyboxWorld`) |
| Third-person player | Stub |
| Knife / gun / grenade | Stubs |
| Dumb undead AI | Stub (sight → chase → melee) |
| Nanite pickup → Soma melee buff | Stub |
| World Delta Save (one parcel) | Stub (`.gwd`) |
| Clone Bank (10% tax, 3 slots) | Stub |
| Perf rules (no full Chaos, AI caps, delta-only save) | Documented + coded |

**This cloud environment cannot run Unreal Editor.** Open the project on a machine with UE 5.5 — see [`Docs/UE5-CREATE-STEPS.md`](Docs/UE5-CREATE-STEPS.md).

## Quick start (on a UE 5.5 PC)

1. Generate project files from `GoneWrong.uproject` and compile.
2. New Level → **Open World** → save `Content/Maps/Chicago_Greybox_P`.
3. Set as Game Default Map; GameMode = `GoneWrongGameMode`.
4. **Play** — greybox auto-spawns.

### Controls

| Input | Action |
|-------|--------|
| WASD / Mouse | Move / look |
| Space | Jump |
| LMB | Fire active weapon |
| 1 / 2 / 3 | Knife / Gun / Grenade |
| F5 | Record nanite clone (costs 10% load; flushes world delta) |

## Layout (compressed Chicago)

```
[ Medical stub ]     [ Loop / L-track stub ]
         \               /
          [ corridor strip ]
                 |
     [ South Side Grid Foothold — START ]
         safehouse · clone recorder · demo parcel
```

## Docs

- [`Docs/UE5-CREATE-STEPS.md`](Docs/UE5-CREATE-STEPS.md) — exact editor create/open steps
- [`Docs/PERF-NOTES.md`](Docs/PERF-NOTES.md) — Phase 0 perf gates (no full Chaos)
- [`Docs/CLONE-SAVE-ECONOMY.md`](Docs/CLONE-SAVE-ECONOMY.md) — world delta vs clone bank
- [`Content/README.md`](Content/README.md) — map/content workflow

## Legacy

Prior Godot “Blank Slate” sample is preserved under [`archive/godot-blank-slate/`](archive/godot-blank-slate/) (not the game target — engine is locked to UE5).
