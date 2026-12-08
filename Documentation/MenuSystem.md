# Main menu and cat selection implementation

Status: integrated into the original `CatVentures.uproject` workspace on 2026-12-08. The implementation was first built in `Saved/MenuImplementation`. The original workspace retains its existing `/Game/Blueprints/Character/BP_ThirdPersonCharacter`, `/Game/Blueprints/Core/BP_CatVentureGameInstance`, and unused `/Game/Blueprints/GameModes/BP_MainMenuGameMode`. The original menu map and GameMode were backed up under `Saved/MenuIntegrationBackup_20261208`; only the map was replaced. A new menu GameMode was created so the developer's open Editor and locked asset could be left alone.

The already-open Editor process predates the new native module. Its user test failed to load `/Script/CatVentures` and the menu Blueprint parent classes. Reopen the project before editing or testing the menu; a fresh headless Editor process loaded those assets and passed 29/29 checks. Codex has not restarted the developer's Editor without permission.

## Runtime flow

- `Config/DefaultEngine.ini` sets `GameDefaultMap=/Game/Maps/MainMenuMap.MainMenuMap` and `GameInstanceClass=/Game/Blueprints/Core/BP_CatVentureGameInstance.BP_CatVentureGameInstance_C`. `EditorStartupMap` remains `/Game/ThirdPerson/Maps/ThirdPersonMap.ThirdPersonMap`.
- `/Game/Maps/MainMenuMap` overrides its GameMode with `/Game/Blueprints/Menu/BP_IntegratedMainMenuGameMode`, a child of native `ACatMenuGameMode`. It uses `/Game/Blueprints/Menu/BP_CatMenuPlayerController` and Unreal's blank `AHUD`, keeping the gameplay HUD separate.
- `/Game/Blueprints/Menu/WBP_CatMenu` inherits native `UCatMenuWidget`. Its runtime UMG tree has Main, Selection and Options screens. Main buttons: New Game, Continue, Options, Quit. The selection screen has arrows, dynamic counter, Back and Start Game. Options supports windowed/fullscreen and VSync through `UGameUserSettings`.
- Continue checks for a `UCatMenuSaveGame` with format version 1 in slot `CatVentures_v1`. No save writer or full persistence system was added, so Continue is disabled in a fresh project.
- `ACatMenuPlayerController` reads the selection from the selection preview, sets `SelectedCatMaterial`, `SelectedCatMaterialIndex` and `bHasSelectedCatMaterial` on the existing `/Game/Blueprints/Core/BP_CatVentureGameInstance`, and opens `/Game/ThirdPerson/Maps/ThirdPersonMap`. The gameplay GameMode uses `/Game/ThirdPerson/Blueprints/BP_CatCharacter`, which now calls `ApplyMenuCatSelection` at BeginPlay to apply a valid selected material to mesh slot 0. The separate `/Game/Blueprints/Character/BP_ThirdPersonCharacter` also has older selection logic but is not the gameplay default pawn. Respawning or restarting in the same process retains the GameInstance selection. The active pawn Blueprint compiled and its links were verified, but a visual menu-to-game test is pending.

## Preview and map

- `/Game/Blueprints/Menu/BP_MenuCatPreview` inherits native `AMenuCatPreview`. It uses `/Game/Assets/CartoonCats/Cat/Meshes/Mesh_CartoonCat`, one `CartoonCat` material slot, `/Game/Assets/CartoonCats/Cat/Animations/Anim_CartoonCat_Idle_1`, the existing licking montage, and `/Game/Blueprints/Menu/Animations/AM_MenuCat_Idle_2` (a montage wrapper around an imported idle sequence, with no new animation authored). The editable material array contains the 12 desktop `/Game/Assets/CartoonCats/Cat/Materials/M_CartoonCat_color_{1..12}` materials. Selection wraps by the array length and changes the material on the same actor without touching animation playback.
- `AMenuCatPreview` exposes default material, idle sequence, montage array, random/sequential order, minimum/maximum delay, play speed, automatic playback, repeat, visual scale and rotation. It plays idle between nonoverlapping montages. Its actor does not contain gameplay movement, health, input, checkpoint or death behavior. Root motion is ignored in its single-node animation instance and component location is reset between montages.
- The map places two `BP_MenuCatPreview` actors, `MainMenuCat` and `SelectionCat`, with separate montage arrays and transforms. The `MainMenuCamera` and `CatSelectionCamera` actors are tagged and have editable transforms and fields of view. The controller blends between them. The background contains ten placed `/Game/Urban_Street/` meshes including building pieces, a balcony, fire escape, trees and street props. It is a temporary menu composition.
- Both menu cameras have `CameraComponent.bConstrainAspectRatio=false`, allowing the scene to fill the viewport at different window ratios without camera letterbox bars. Their existing positions and fields of view remain unchanged. Live properties and map save were checked; framing at different resolutions was not visually tested.

## Where to customize

| Change | Edit in Unreal |
| --- | --- |
| Title, font asset and sizes, text/hover/pressed colours, screen fade, button spacing, anchors and sizes | `/Game/Blueprints/Menu/WBP_CatMenu` Class Defaults (native `UCatMenuWidget` properties). |
| Camera position, rotation and FOV | `MainMenuCamera` and `CatSelectionCamera` actors in `/Game/Maps/MainMenuMap`. |
| Cat position, actor rotation and visual scale | `MainMenuCat` and `SelectionCat` actors in `/Game/Maps/MainMenuMap`; `PreviewScale` and `PreviewRotation` in actor Details. |
| Available coats and idle/montages/timing | `/Game/Blueprints/Menu/BP_MenuCatPreview` Class Defaults or individual actor overrides. Add materials to `CatMaterials`; selection logic uses its length. Main menu and selection actors have separate montage overrides. |
| Gameplay map and camera blend | `/Game/Blueprints/Menu/BP_CatMenuPlayerController` Class Defaults. |
| Menu controller, spectator pawn and blank HUD | `/Game/Blueprints/Menu/BP_IntegratedMainMenuGameMode` Class Defaults. |
| Default startup map and GameInstance | `Config/DefaultEngine.ini` GameMapsSettings. |

## Checks and limits

- **Compiled in the original workspace:** `CatVenturesEditor Win64 Development` and `CatVentures Win64 Development` succeeded with Unreal Engine 5.8.4 and Visual Studio 14.50.
- **Validated in a headless original-project editor:** 29 checks passed, including Blueprint compilation for the preview, controller, widget, integrated menu GameMode, GameInstance and gameplay GameMode; 12 desktop materials; idle and montage references; preview wrap; menu map GameMode override; Urban Street scenery; two cameras; and two preview cats. The validation report is `Saved/menu_validation.json`.
- **Runtime startup checked:** a hidden `UnrealEditor-Cmd.exe -game -nullrhi` launch logged `CatMenu: widget=ready mainPreview=ready selectionPreview=ready mainCamera=ready selectionCamera=ready gameInstance=BP_CatVentureGameInstance_C`. The run was stopped after 14 seconds. The pre-existing GameFeatureData asset-manager rule error and experimental toolset Python initialization errors appeared; no menu-specific startup error appeared.
- **Standalone executable limitation:** an uncooked `Binaries/Win64/CatVentures.exe` launch asserted in `FBufferReaderBase::Serialize`. This does not establish a packaged-build failure; packaging was not tested.
- **Not visually or interactively tested:** widget composition at different resolutions, mouse/keyboard/controller clicks, camera framing, preview animation playback, Options changes, Start Game handoff, gameplay movement/jumping/grooming/health/HUD, restart or respawn. The developer's active Editor was not controlled or closed. There is no complete save system, so Continue remains disabled until a compatible writer exists.
