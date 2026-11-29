# Performance Notes — Phase 0 (Chicago greybox)

Aligned with design plan §12. **Performance is a ship gate from Phase 0**, not polish.

## Hard rules baked into this scaffold

| Lever | Phase 0 implementation |
|-------|-------------------------|
| **No full Chaos everywhere** | Greybox uses static `BasicShapes/Cube` only. No Geometry Collections on Loop towers. Staged mesh/scale swaps on `AParcelActor` stand in for Level Instance rebuilds. |
| **World Partition ready** | Open World map workflow documented; streaming cell size should track `BlockSizeCm` (8000). GameMode/greybox do not sync-load whole districts. |
| **World Delta Save** | Persists **parcel IDs + state enums only** (`.gwd` text stub). Never dump World Partition. Cap growth per claimed district as city-state expands. |
| **AI caps** | `AChicagoGreyboxWorld::MaxSimulatedUndead` default **24**. Light foothold spawns few; heavy Loop/Medical spike **locally**. |
| **HLOD** | Deferred — River North / North Affluent / lake edge are non-enterable later. Do not author full actors for skyline surrounds in Phase 0. |
| **Nanite/Lumen** | Project enables Nanite + Lumen defaults; measure on **High @ 1080p**. Epic may dip. |

## Proposed PC targets (pending user lock)

| Metric | Target |
|--------|--------|
| Reference HW | Ryzen 5 / i5-class + RTX 3060 12GB-class, 16GB+ RAM |
| Slice combat / traversal | **60 FPS** avg @ 1080p High |
| 1% lows | ≥ **45 FPS** with streaming |
| Streaming hitch | ≤ **50 ms** normal; no ≥ **100 ms** in combat approach |
| Delta save / load | Save ≤ **2 s**, apply ≤ **3 s** for slice delta |
| Chaos | ≤ few active GCs (none in Phase 0 greybox) |

## What to profile first on a UE machine

1. PIE in foothold with default undead count — frame time + GT.
2. Walk corridor → Loop stub — streaming hitch if WP enabled.
3. `AdvanceTowardFortified` + F5 record — save hitch.
4. Raise `LoopUndeadCount` until 1% lows break; set hard cap below that.

## Explicit non-goals for Phase 0

- Full skyscraper collapse simulation
- Runtime Landscape sculpt
- Uncapped drone/automation sim
- Cooking the entire metro as always-loaded actors
