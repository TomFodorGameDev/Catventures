# Cat Ventures project memory

Last updated: 2026-12-09. Project: `CatVentures.uproject`, Unreal Engine 5.8.

## Character foundation and development playground (2026-12-09)

`/Game/ThirdPerson/Blueprints/BP_CatCharacter` now exposes normal speed 300 cm/s, sprint speed 500 cm/s, look sensitivity multiplier 1, and grooming enabled by default, alongside existing randomized 30–90 second grooming variables. Built-in CharacterMovement and camera component settings remain the controls for acceleration, braking, friction, turning, jump, gravity, air control, arm distance, FOV and lag. `/Game/ThirdPerson/Input/Actions/IA_Sprint` maps Left Shift and gamepad left-stick click through `/Game/ThirdPerson/Input/IMC_Default`; it replaces the raw Shift event and also governs grooming's sprint exclusion. Values and existing appearance handoff were preserved. `BP_CatCharacter` compiled with warnings as errors and was saved clean; no gameplay test was performed.

The separate development map `/Game/Development/Maps/L_CatPlayground` uses `BP_ThirdPersonGameMode` and contains labelled movement, jump height/gap, beam, balcony/AC, stairs/ramp, low-clearance/camera, drop and future-interaction stations with a safe PlayerStart and connecting paths. A hidden commandlet reported 116 actors, expected labels, one PlayerStart, correct GameMode and a successful save; its process exit was 1 due to local Zen/DDC and pre-existing GameFeatureData errors. The open Editor remained on `ThirdPersonMap`, and startup/menu destination settings were unchanged. Collision review found a roughly 77.2 × 19.2 × 44.0 cm reference-pose mesh inside a 70 cm wide × 180 cm tall capsule; no collision value was changed. Exact layout, tuning, collision analysis and manual tests are in [CharacterFoundation.md](CharacterFoundation.md).

## Character technical audit (2026-12-09)

Read-only Unreal MCP inspection of `/Game/ThirdPerson/Blueprints/BP_CatCharacter`, `/Game/Characters/Mannequins/Animations/ABP_Cat`, `/Game/ThirdPerson/Input/IMC_Default`, `/Game/Blueprints/UI/WBP_MainWindow` and component defaults is recorded in [CharacterTechnicalAudit_20261209.md](CharacterTechnicalAudit_20261209.md). The active pawn sets 300 cm/s at BeginPlay and 500 cm/s while Left Shift is held; jump Z is 700 cm/s, gravity scale 1.75, air control 0.35, and the spring arm is 500 cm. Crouch, climb, fall damage, checkpoint respawn and automatic death recovery were not found in the inspected active graphs. No play test was run.

**Current experimental grooming frequency:** The live `BP_CatCharacter` class defaults inspected on 2026-12-09 are `MinWaitForCatLick=30` and `MaxWaitForCatLick=90` seconds, used by a random float delay. Earlier documentation's 3090-second setting is historical/stale, not the current inspected default or a fixed requirement.

**Developer-confirmed gameplay (2026-12-09):** The basic main menu, cat selection and selected appearance handoff/persistence work in the developer's testing. Exact death/restart and cross-launch persistence cases were not separately confirmed. The earlier open-Editor missing-module failure and pending visual handoff note below describe the earlier 2026-12-08 state, superseded for the basic flow by this confirmation.

## Permanent non-intrusive development rule

Codex must allow the developer to keep using the computer normally. Prefer Unreal MCP, terminal commands, scripts, direct file operations and non-interactive checks. Do not control the physical mouse or keyboard, switch active windows, bring apps forward unnecessarily, launch disruptive visible sessions, or restart/close Unreal without permission. If foreground interaction is genuinely necessary, explain why, identify any non-intrusive alternative, request permission, and continue independent work. The full permanent rules are in [`AGENTS.md`](../AGENTS.md).

## Main menu integration (2026-12-08)

**Selected coat gameplay handoff fix (2026-12-08):** The menu already stores the selected material in `/Game/Blueprints/Core/BP_CatVentureGameInstance`, but `/Game/ThirdPerson/Maps/ThirdPersonMap` uses `/Game/ThirdPerson/Blueprints/BP_CatCharacter` through `BP_ThirdPersonGameMode`; the earlier material application was only on the separate `/Game/Blueprints/Character/BP_ThirdPersonCharacter`. `BP_CatCharacter` now calls its new `ApplyMenuCatSelection` function at BeginPlay, casts the GameInstance, validates `SelectedCatMaterial`, and applies it to mesh material slot 0. Existing movement/grooming execution remains connected. The Blueprint compiled with warnings treated as errors and was saved through the open Editor. A headless map inspection confirmed the gameplay GameMode/pawn assignment, though the commandlet exited with unrelated startup errors. Runtime menu click-through and visual confirmation are still pending.

**Menu camera framing fix (2026-12-08):** `MainMenuCamera` and `CatSelectionCamera` in `/Game/Maps/MainMenuMap` now have `CameraComponent.bConstrainAspectRatio=false`, so their view fills the game viewport instead of drawing top/bottom letterbox bars. Their transforms and fields of view were retained. The change was made and saved through the open Editor's Unreal MCP without moving the viewport or starting PIE. Both live component values were read back as `false`, and the map was reported clean after saving. Visual gameplay framing at multiple window sizes has not been tested.

The main menu implementation from `Saved/MenuImplementation` is integrated into this original workspace. `CatVentures.uproject` declares the `CatVentures` runtime module; `Config/DefaultEngine.ini` starts at `/Game/Maps/MainMenuMap` with `/Game/Blueprints/Core/BP_CatVentureGameInstance`. Native classes are under `Source/CatVentures/`. Menu assets are `/Game/Blueprints/Menu/WBP_CatMenu`, `/Game/Blueprints/Menu/BP_CatMenuPlayerController`, `/Game/Blueprints/Menu/BP_MenuCatPreview`, `/Game/Blueprints/Menu/BP_IntegratedMainMenuGameMode`, and `/Game/Blueprints/Menu/Animations/AM_MenuCat_Idle_2`. The map overrides its GameMode with `BP_IntegratedMainMenuGameMode`. The original gameplay character, GameInstance and older locked `/Game/Blueprints/GameModes/BP_MainMenuGameMode` were retained; the latter is unused. The original map and old GameMode were backed up under `Saved/MenuIntegrationBackup_20261208`. Original-project Editor and game C++ builds succeeded, 29 headless validation checks passed, and a hidden Editor runtime startup logged all menu components ready. Visual interaction, Start Game handoff and packaged runtime remain untested. See [MenuSystem.md](MenuSystem.md) for controls, dependencies and test limits.

**User-reported failure investigated:** The still-running Editor process began before the new native module was compiled. Its `Saved/Logs/CatVentures.log` records missing `/Script/CatVentures` and failed parent-class loads for the four menu Blueprints when the user opened and played `MainMenuMap`. A fresh headless Editor process after the user's test loaded the assets and passed 29/29 checks with no missing-script warning. The open Editor must be restarted before that process can test the menu; Codex has requested permission and has not restarted it. The user's exact visible symptom is still pending.

## Confirmed production constraint

Cat Ventures must be designed around the existing imported cat animation library. The team has no capacity to create or commission new custom cat animations. Prioritize reuse with blending, montages, playback speed adjustments, IK and procedural adjustments where practical. Combine existing motion with Blueprint logic, physics and sound effects; design traversal, puzzles and character interactions around available animations. When a proposed mechanic needs missing motion, suggest an alternative using existing assets. Avoid unnecessary animation-system complexity. This is a confirmed production constraint, not a provisional feature proposal. See [AssetInventory.md](AssetInventory.md) for verified animation paths and gaps, and [GameDesign.md](GameDesign.md) for its design implications.

## Pack inventory finding

**Investigated 2026-12-08; no gameplay test:** The CartoonCats pack contains 178 named animation sequences, three blend spaces and a licking montage. It covers directional movement, jumping/landing, crouch movement, scratching, grooming, rest, swimming and combat/social-adjacent actions. Named continuous climbing, ledge hanging, explicit falling, meow and push sequences were not found in that pack. Sampled `_RM`/`_IP` sequences have root motion enabled/disabled respectively; other variants were not individually checked. The `Urban_Street` pack has modular buildings, balconies, doors/windows, fire escape, stairs, pipes, air conditioners, street and café props, vegetation and two example maps, but no named vehicle mesh. These are asset availability findings, not implemented gameplay or tested traversability. See [AssetInventory.md](AssetInventory.md) for grouped exact paths, potential uses and gaps.

## Phase and milestone

**Current phase:** Preproduction and prototyping. **First development milestone:** Courtyard escape vertical slice, as defined in [GameDesign.md](GameDesign.md): movement, camera, jumping/climbing, object interaction, neighbor reaction, pigeon guidance, tree traversal and checkpoint recovery. This milestone is a development target, not a claim that those systems are complete.

## Earlier prototype investigation (historical)

- **Reported in the source GDD:** Courtyard greybox, basic cat controller, nine-heart HUD and timed grooming. The greybox and end-to-end gameplay were not verified in the prior technical investigation.
- **Implemented (observed assets and Blueprint graphs on 2026-12-07):** `/Game/ThirdPerson/Blueprints/BP_CatCharacter` is the default pawn of `/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode`. Its mesh uses `/Game/CartoonCats/Cat/Meshes/Mesh_CartoonCat` and animation class `/Game/Characters/Mannequins/Animations/ABP_Cat`. Its observed graph includes movement/input, health/death and cat licking logic. The animation system's runtime behavior was not play-tested in that investigation.
- **Implemented (observed graph):** `/Game/Blueprints/UI/BP_CatVenture_HUD` creates `/Game/Blueprints/UI/WBP_MainWindow` on BeginPlay. That widget contains health display and restart/quit behavior; it is the gameplay HUD, not a cat selection menu. The nine-heart presentation is reported by the GDD; no new gameplay validation was performed for this documentation update.
- **Historical experimental setting:** A prior investigation recorded 3090 seconds. The 2026-12-09 live class defaults are 30–90 seconds, randomized; this remains subject to playtesting and adjustment.
- **Earlier setting, superseded by the menu integration:** `GameDefaultMap` previously targeted `/Game/CatVenture/Maps/BudapestCourtyard`, which was absent from the inspected tree. The new startup map is `/Game/Maps/MainMenuMap`; final world structure and save architecture remain open.

## Current priorities

1. Establish and test movement, controls, adaptive camera and traversal for the courtyard escape slice.
2. Prototype the slice's object/neighbor interaction, pigeon guidance, courtyard route and checkpoint recovery; tune failure and grooming behavior through playtesting.
3. Decide startup flow, world/level architecture and save/reset behavior before broader city production. These decisions are open, not authorization to implement.

See [Backlog.md](Backlog.md) for provisional priorities, [AssetInventory.md](AssetInventory.md) for verified paths and inventory gaps, and [DevelopmentLog.md](DevelopmentLog.md) for dated investigation history. The [GDD](GameDesign.md) is the design reference; verified Unreal behavior takes precedence for technical claims.

## Historical cat selection investigation

**Investigated, not implemented or play-tested:** The CartoonCats pack has 12 numbered `M_CartoonCat_color_*` materials and 12 corresponding `M_CartoonCat_mobile_*` materials. The cat mesh has one `CartoonCat` material slot. Changing that slot's material is a possible way to carry a selected coat into the existing character while retaining the same skeletal mesh and animation class. Runtime appearance switching and animation continuity remain untested.

**Proposed, not approved for implementation:** A separate cat selection main menu, stable cat ID/material handoff through a custom GameInstance across level travel, and material application in `BP_CatCharacter`. A SaveGame would be needed if selection must survive an application restart. The GDD intends 16 appearances, but only 12 distinct numbered color variants were verified; resolve the other four before promising 16 selectable looks.
