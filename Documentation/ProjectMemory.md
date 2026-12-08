# Cat Ventures project memory

Last updated: 2026-12-08. Project: `CatVentures.uproject`, Unreal Engine 5.8.

## Confirmed production constraint

Cat Ventures must be designed around the existing imported cat animation library. The team has no capacity to create or commission new custom cat animations. Prioritize reuse with blending, montages, playback speed adjustments, IK and procedural adjustments where practical. Combine existing motion with Blueprint logic, physics and sound effects; design traversal, puzzles and character interactions around available animations. When a proposed mechanic needs missing motion, suggest an alternative using existing assets. Avoid unnecessary animation-system complexity. This is a confirmed production constraint, not a provisional feature proposal. See [AssetInventory.md](AssetInventory.md) for verified animation paths and gaps, and [GameDesign.md](GameDesign.md) for its design implications.

## Pack inventory finding

**Investigated 2026-12-08; no gameplay test:** The CartoonCats pack contains 178 named animation sequences, three blend spaces and a licking montage. It covers directional movement, jumping/landing, crouch movement, scratching, grooming, rest, swimming and combat/social-adjacent actions. Named continuous climbing, ledge hanging, explicit falling, meow and push sequences were not found in that pack. Sampled `_RM`/`_IP` sequences have root motion enabled/disabled respectively; other variants were not individually checked. The `Urban_Street` pack has modular buildings, balconies, doors/windows, fire escape, stairs, pipes, air conditioners, street and café props, vegetation and two example maps, but no named vehicle mesh. These are asset availability findings, not implemented gameplay or tested traversability. See [AssetInventory.md](AssetInventory.md) for grouped exact paths, potential uses and gaps.

## Phase and milestone

**Current phase:** Preproduction and prototyping. **First development milestone:** Courtyard escape vertical slice, as defined in [GameDesign.md](GameDesign.md): movement, camera, jumping/climbing, object interaction, neighbor reaction, pigeon guidance, tree traversal and checkpoint recovery. This milestone is a development target, not a claim that those systems are complete.

## Current prototype

- **Reported in the source GDD:** Courtyard greybox, basic cat controller, nine-heart HUD and timed grooming. The greybox and end-to-end gameplay were not verified in the prior technical investigation.
- **Implemented (observed assets and Blueprint graphs on 2026-12-07):** `/Game/ThirdPerson/Blueprints/BP_CatCharacter` is the default pawn of `/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode`. Its mesh uses `/Game/CartoonCats/Cat/Meshes/Mesh_CartoonCat` and animation class `/Game/Characters/Mannequins/Animations/ABP_Cat`. Its observed graph includes movement/input, health/death and cat licking logic. The animation system's runtime behavior was not play-tested in that investigation.
- **Implemented (observed graph):** `/Game/Blueprints/UI/BP_CatVenture_HUD` creates `/Game/Blueprints/UI/WBP_MainWindow` on BeginPlay. That widget contains health display and restart/quit behavior; it is the gameplay HUD, not a cat selection menu. The nine-heart presentation is reported by the GDD; no new gameplay validation was performed for this documentation update.
- **Experimental setting:** The current grooming interval is 3090 seconds. This is a tuning value, not a permanent design requirement. The GDD's 30–90 second suggestion is also subject to playtesting and adjustment.
- **Investigated setting:** `Config/DefaultEngine.ini` sets `EditorStartupMap` to `/Game/ThirdPerson/Maps/ThirdPersonMap`, `GameDefaultMap` to `/Game/CatVenture/Maps/BudapestCourtyard`, and `GlobalDefaultGameMode` to `BP_ThirdPersonGameMode`. The targeted `BudapestCourtyard.umap` was absent from the previously inspected `Content` tree. **The map configuration is temporary and intentional for experimentation, not an immediate bug fix.** Final startup map, world structure, level transitions and streaming architecture are unresolved; startup behavior has not been tested.

## Current priorities

1. Establish and test movement, controls, adaptive camera and traversal for the courtyard escape slice.
2. Prototype the slice's object/neighbor interaction, pigeon guidance, courtyard route and checkpoint recovery; tune failure and grooming behavior through playtesting.
3. Decide startup flow, world/level architecture and save/reset behavior before broader city production. These decisions are open, not authorization to implement.

See [Backlog.md](Backlog.md) for provisional priorities, [AssetInventory.md](AssetInventory.md) for verified paths and inventory gaps, and [DevelopmentLog.md](DevelopmentLog.md) for dated investigation history. The [GDD](GameDesign.md) is the design reference; verified Unreal behavior takes precedence for technical claims.

## Cat selection investigation

**Investigated, not implemented or play-tested:** The CartoonCats pack has 12 numbered `M_CartoonCat_color_*` materials and 12 corresponding `M_CartoonCat_mobile_*` materials. The cat mesh has one `CartoonCat` material slot. Changing that slot's material is a possible way to carry a selected coat into the existing character while retaining the same skeletal mesh and animation class. Runtime appearance switching and animation continuity remain untested.

**Proposed, not approved for implementation:** A separate cat selection main menu, stable cat ID/material handoff through a custom GameInstance across level travel, and material application in `BP_CatCharacter`. A SaveGame would be needed if selection must survive an application restart. The GDD intends 16 appearances, but only 12 distinct numbered color variants were verified; resolve the other four before promising 16 selectable looks.
