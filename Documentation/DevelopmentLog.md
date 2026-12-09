# Development log

## 2026-12-09 — Configurable character and gameplay playground

**Implemented:** In the active `/Game/ThirdPerson/Blueprints/BP_CatCharacter`, added editable `NormalMoveSpeed=300`, `SprintSpeed=500`, `LookSensitivity=1` and `bEnableGrooming=true`; grouped them with existing `MinWaitForCatLick=30` and `MaxWaitForCatLick=90`. Replaced the three literal normal/sprint speed inputs with the named variables, multiplied both look axes by sensitivity 1, and gated the initial grooming schedule. Added Boolean `/Game/ThirdPerson/Input/Actions/IA_Sprint` and Left Shift/gamepad left-stick-click mappings in `/Game/ThirdPerson/Input/IMC_Default`; removed the raw Shift event and used sprint state for grooming exclusion. Preserved BeginPlay appearance application, movement, jumping, HUD delegates, montage interruption and all tuning values. The character was already dirty in the developer's Editor; edits were made to that in-memory asset, and its combined state was saved. Disk backups before these changes are in `Saved/BP_CatCharacter_before_foundation_20261209.uasset` and `Saved/IMC_Default_before_foundation_20261209.uasset`.

**Playground:** Created `/Game/Development/Maps/L_CatPlayground` in a separate hidden commandlet, leaving the open Editor on `ThirdPersonMap`. It uses the existing gameplay GameMode, simple labelled greybox stations, safe PlayerStart, connecting paths, existing balcony/AC/stairs reference meshes and basic lighting. No startup map, menu or gameplay destination was changed.

**Checks actually run:** `BP_CatCharacter` compiled with warnings as errors and saved clean via Unreal MCP; read-back confirmed defaults, input/mapping values and key graph links. The hidden commandlet created, reloaded and saved the map, reporting 116 actors, all expected station labels, one PlayerStart and correct gameplay GameMode. Its process exited 1 because of local Zen/DDC and pre-existing GameFeatureData errors after the successful validation printout. No visible PIE, controller play test, collision course or visual animation test. Mesh bounds and alignment were inspected, but capsule/mesh values were not changed. See [CharacterFoundation.md](CharacterFoundation.md) for all measurements, tuning locations, validation limits and recommended manual tests.

## 2026-12-09 — Read-only character technical audit

Inspected the active `/Game/ThirdPerson/Blueprints/BP_CatCharacter`, `/Game/Characters/Mannequins/Animations/ABP_Cat`, `/Game/ThirdPerson/Input/IMC_Default`, `/Game/Blueprints/UI/WBP_MainWindow`, movement/camera/collision component templates, imported animation references and relevant config using read-only Unreal MCP queries. Recorded exact settings, graph paths, missing traversal/fall-damage systems, theoretical jump estimates, configurable parameters, limitations and provisional priorities in [CharacterTechnicalAudit_20261209.md](CharacterTechnicalAudit_20261209.md). No gameplay changes, Blueprint compilation or play test. A hidden read-only commandlet probe failed to complete cleanly because of local Zen/DDC cache and existing GameFeatureData errors; its result was not used for audit claims.

**Correction:** Live grooming defaults are a randomized 30–90 seconds, superseding the earlier 3090-second note. **Developer confirmation:** The basic menu, cat selection and selected appearance handoff/persistence work; death/restart and cross-launch cases were not separately verified.

## 2026-12-08 — Selected coat on the playable cat

**Investigated and fixed:** The menu's `ACatMenuPlayerController::StoreSelection` writes `SelectedCatMaterial` to `/Game/Blueprints/Core/BP_CatVentureGameInstance`. `BP_ThirdPersonGameMode` uses `/Game/ThirdPerson/Blueprints/BP_CatCharacter` as its default pawn, while the existing `ApplySelectedCatMaterial` logic was on the separate `/Game/Blueprints/Character/BP_ThirdPersonCharacter`. Added `ApplyMenuCatSelection` to the active `BP_CatCharacter` and called it at BeginPlay before its existing `MaxWalkSpeed` and licking setup. The function obtains the selected material from the custom GameInstance, checks it is valid, and sets mesh element 0. It leaves the default coat when no selection exists.

**Preservation and checks:** `BP_CatCharacter` was already dirty in the developer's open Editor. Edited that in-memory asset through Unreal MCP, preserving its existing graph and saving the combined state; backed up the prior disk asset to `Saved/BP_CatCharacter_before_menu_coat_fix_20261208.uasset`. Verified the BeginPlay execution links, function data/exec links, successful Blueprint compilation with warnings as errors, and a clean saved asset. A separate headless map inspection confirmed `/Game/ThirdPerson/Maps/ThirdPersonMap` selects `/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode` and its `BP_CatCharacter` default pawn; that commandlet returned exit code 1 because of startup/cache and existing GameFeatureData errors despite printing the requested result. The developer's open Editor remained connected. No visible PIE test or actual menu-to-game visual confirmation was run.

## 2026-12-08 — Menu camera viewport framing

**Implemented:** In `/Game/Maps/MainMenuMap`, set `CameraComponent.bConstrainAspectRatio=false` on `MainMenuCamera` and `CatSelectionCamera`. Before the change both were `true`; their aspect ratios were approximately 1.8663 and 1.7778 respectively. This removes camera aspect letterboxing while preserving both camera transforms and fields of view (70° and 42°). Backed up the map to `Saved/MainMenuMap_before_fullscreen_camera_20261208.umap` before saving through Unreal MCP in the already-open Editor.

**Verified:** Read both live camera component values back as `false`; Unreal MCP reported the map saved and no longer dirty. No visible PIE session or multi-resolution visual test was run.

## 2026-12-08 — Main menu failure reported in the active Editor

**Investigation; no gameplay or settings change.** The developer reported that the integrated menu was broken in play. The Editor session in `Saved/Logs/CatVentures.log` began before `UnrealEditor-CatVentures.dll` was built, then logged `Failed to find script package for import object 'Package /Script/CatVentures'` and failed parent loads for `/Game/Blueprints/Menu/WBP_CatMenu`, `BP_CatMenuPlayerController`, `BP_IntegratedMainMenuGameMode` and `BP_MenuCatPreview` when `MainMenuMap` loaded. After that test, a fresh headless Editor process ran the 29 menu checks again: all passed, and its log contained no missing `/Script/CatVentures` warnings. The original Editor process is still open; restart permission was requested under the non-intrusive development rule. The visible symptom and a post-restart interactive retest are pending.

## 2026-12-08 — Main menu integrated into original workspace

Copied the menu runtime module, widget/controller/preview Blueprints, idle montage wrapper and menu map from `Saved/MenuImplementation` into the original `CatVentures.uproject`; set the game startup map and GameInstance in `Config/DefaultEngine.ini`. Preserved the original `/Game/Blueprints/Character/BP_ThirdPersonCharacter` and `/Game/Blueprints/Core/BP_CatVentureGameInstance`. Because the developer's open Editor locked the older `/Game/Blueprints/GameModes/BP_MainMenuGameMode`, created `/Game/Blueprints/Menu/BP_IntegratedMainMenuGameMode` headlessly and assigned it as `/Game/Maps/MainMenuMap`'s GameMode override. The old GameMode remains unused. Backups of the original map and old GameMode are under `Saved/MenuIntegrationBackup_20261208`.

**Checks actually run:** Original-project `CatVenturesEditor` and `CatVentures` Win64 Development C++ builds succeeded. A headless Editor script completed 29 of 29 checks, including Blueprint compilation, menu GameMode/controller assignment, materials, montages, scenery, cameras, preview cats and appearance wrap; report: `Saved/menu_validation.json`. A hidden `UnrealEditor-Cmd.exe -game -nullrhi` run logged widget, both cats, both cameras and GameInstance ready. An uncooked standalone `CatVentures.exe` launch asserted while reading content; packaged runtime behavior was not tested. No visual click-through, animation observation or gameplay handoff test was performed. Pre-existing GameFeatureData and experimental toolset Python initialization errors appeared in commandlet/runtime logs. The developer's open Editor was not closed or controlled. See [MenuSystem.md](MenuSystem.md).

## 2026-12-08 — Imported pack inventory

**Read-only investigation; documentation updated, no asset or gameplay changes.** Enumerated 182 cat animation files and 364 `Urban_Street` files by path, grouped available sequences and environment meshes by design purpose in [AssetInventory.md](AssetInventory.md), and summarized implications in [ProjectMemory.md](ProjectMemory.md). Sampled Unreal asset registry `bEnableRootMotion` tags on matching `_RM` and `_IP` sequences plus licking and vertical scratching; the sampled pairs matched their suffixes. No animation playback, `ABP_Cat` reference audit, mesh collision/scale inspection, demo-map layout review or gameplay test was performed.

**Design opportunities, not implemented:** Vertical routes using balconies, fire escape, air conditioners, pipes and stairs; noise/cover puzzles using pots, furniture, carts and containers. Pack-level gaps include no named vehicle mesh and no named continuous climb, ledge-hang, fall, push or meow animation. Missing names do not prove absence elsewhere in the project.

## 2026-12-08 — Persistent documentation finalization

**Documentation only; no gameplay implementation, Blueprint validation or play test.** Converted `Cat_Ventures_GDD_Clean.docx` v1.2 into [GameDesign.md](GameDesign.md), preserving the creative vision, gameplay requirements, proposed labels and open design items. Updated [ProjectMemory.md](ProjectMemory.md) with the preproduction/prototyping phase, courtyard escape vertical slice, reported prototype, prior verified Blueprint findings and current priorities. Expanded [Backlog.md](Backlog.md) into provisional P0–P3 design work without authorizing implementation. Updated [AssetInventory.md](AssetInventory.md) to acknowledge `Content/Urban_Street/` and defer detailed environment/animation inventories. Expanded `AGENTS.md` with permanent development and documentation rules.

**Clarified:** The current map configuration is intentional and temporary; final startup map, world structure, transitions and streaming remain undecided. The 3090-second grooming interval is experimental; the GDD's 30–90-second suggestion is not final. Retained the prior finding of 12 verified numbered cat appearances versus 16 intended appearances. No extensive asset scan or repeat Blueprint investigation was performed.

## 2026-12-07 — Cat customization investigation

**Investigated; no gameplay implementation or play test.** Inspected project files and read only Unreal Editor queries for `BP_CatCharacter`, `BP_ThirdPersonGameMode`, the HUD/widget graphs, the cat mesh, and available materials.

- Confirmed `BP_ThirdPersonGameMode` uses `BP_CatCharacter` as default pawn and `BP_CatVenture_HUD` as HUD.
- Confirmed `BP_CatCharacter` uses `Mesh_CartoonCat` with `ABP_Cat`; the mesh has one `CartoonCat` material slot and no material overrides on the character default mesh component.
- Found 12 numbered color materials (`1`–`12`) and 12 mobile counterparts. No color materials numbered `13`–`16` were found.
- Found that `WBP_MainWindow` is the current gameplay HUD, with health, restart, and quit logic. Its restart action opens `ThirdPersonMap`.
- Proposed a separate main menu, GameInstance selection handoff, and material application in `BP_CatCharacter`. This is a design proposal only; compatibility and runtime behavior remain untested.
- `Config/DefaultEngine.ini` points `GameDefaultMap` at `/Game/CatVenture/Maps/BudapestCourtyard`, while no matching map file exists in the inspected project tree. This setting has not been tested at launch.

## 2026-12-07 — Project memory setup

**Documentation only:** Created the project instructions and four documentation files. No gameplay code, Blueprints, assets, maps, or project settings were changed for this setup.
