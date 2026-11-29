# Content

Binary Unreal assets (`.uasset` / `.umap`) are **not** authored on the cloud VM (no Unreal Editor install).

## First open in UE 5.5

1. Open `GoneWrong.uproject` (see `Docs/UE5-CREATE-STEPS.md` if association fails).
2. Create **File → New Level → Open World** (World Partition) and save as `Content/Maps/Chicago_Greybox_P`.
3. Set Game Default Map to that level in Project Settings (or update `Config/DefaultEngine.ini`).
4. Place `ChicagoGreyboxWorld` **or** press Play — `GoneWrongGameMode` auto-spawns and rebuilds the greybox.
5. Optional: **Tools → Gone Wrong: Build Chicago Greybox** to regenerate.

## Expected layout (procedural)

| Zone | Nanite pressure | Contents |
|------|-----------------|----------|
| South Side Grid Foothold | Light | 5×5 block grid, safehouse, clone recorder pillar, demo parcel, sparse undead, Soma pickup |
| Corridor strip | Contested | Road + barriers toward core |
| Loop stub | Heavy | Mid-rise boxes, L-track stub, denser undead, richer nanite pickup |
| Medical stub | Heavy | Two linked wing shells + undead |

## Blueprints (optional polish)

Create BP children under `Content/Blueprints/` for mesh/VFX only; keep logic in C++ for Phase 0.
