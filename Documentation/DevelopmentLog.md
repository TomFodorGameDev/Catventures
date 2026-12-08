# Development log

## 2026-12-08 — Main menu and cat selection implementation

**Isolated worktree; not integrated into the original open editor workspace.** Started from GitHub `main` at `f007c05` and brought in documentation and `/Game/Urban_Street/` from project commit `f09032d`. The newer upstream layout already had `/Game/Blueprints/Character/BP_UICatAvatar`, `/Game/Blueprints/Core/BP_CatVentureGameInstance`, `/Game/Blueprints/GameModes/BP_MainMenuGameMode`, `/Game/Blueprints/UI/MainUI/BP_MainMenuPlayerController` and a mostly empty `/Game/Maps/MainMenuMap`. Read-only graph inspection found appearance array cycling and GameInstance material handoff, but empty widget screen functions and Continue opening gameplay without a save. The upstream gameplay character is now `/Game/Blueprints/Character/BP_ThirdPersonCharacter` and already applies a GameInstance-selected material at BeginPlay.

Added native runtime classes with editable Blueprint defaults, a separate `WBP_CatMenu`, two `BP_MenuCatPreview` actors, an idle-sequence montage wrapper, ten Urban Street meshes and two cameras. Configured the existing menu GameMode and GameInstance, changed the game startup map, and kept the editor startup map. No gameplay map or gameplay Blueprint graph was edited. Full asset paths and customization instructions are in [MenuSystem.md](MenuSystem.md).

**Checks actually run:** Unreal Engine 5.8.4 C++ `CatVenturesEditor Win64 Development` and `CatVentures Win64 Development` builds succeeded. Headless Blueprint compilation completed for six relevant assets. Headless editor checks confirmed 12 desktop materials, two montages, scenery/cameras/previews, map GameMode override, dynamic right/left appearance wrapping and same-actor material application. A ten-second `-game -nullrhi` launch loaded the menu map and GameMode; its log confirmed the menu widget, both previews, both cameras and the configured GameInstance were ready, with no menu-specific errors. The pre-existing GameFeatureData asset-manager rule error remains. No visual inspection, button click-through, animation playback observation, gameplay handoff, resolution sweep or gameplay regression test was performed because the user's desktop was not controlled.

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
