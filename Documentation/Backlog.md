# Backlog

All priorities are **provisional**. Entries are planned work or open investigations, **not approval to implement**. Design scope comes from [GameDesign.md](GameDesign.md); current implementation status is in [ProjectMemory.md](ProjectMemory.md).

| Priority | Item | Status and next question or step |
| --- | --- | --- |
| P0 | Character movement and input | Normal/sprint speed and look sensitivity are editable; `IA_Sprint` maps Left Shift and gamepad left-stick click. Manually test both devices, acceleration/braking, grooming interruption and responsiveness in `L_CatPlayground` before any rebalance. |
| P0 | Camera and traversal | `L_CatPlayground` now contains measured camera, jump, beam, stairs, gap and drop stations. Manually validate landing visibility, obstruction, jump range, narrow routes and safe ledge behavior. Climb, balance and fall damage remain unimplemented; parameters are experimental. |
| P0 | Courtyard slice route | Validate the reported courtyard greybox and establish a readable balcony-to-tree-to-third-floor path with a return route. |
| P1 | Environmental interactions | Prototype meow, swat/push, scratch, object reset and contextual feedback; start with the pot/neighbor door interaction. |
| P1 | Pigeon guidance | Prototype visible movement, landing and directional cooing without a chase timer; consider optional cues/hints. |
| P1 | Courtyard puzzles | Test neighbor door timing, tree branches, landing geometry and route discovery; keep failures recoverable and completed routes reusable. |
| P1 | Checkpoints, lives and saving | Validate existing HUD/health behavior; design nine-heart loss/recovery, zero-heart checkpoint reset, autosave, Continue, optional manual saves, safe spawn and world-state persistence. Save/reset details remain unresolved. |
| P1 | Grooming tuning | Verify cancellation, fast-move/jump exclusion and ledge transitions. Current 30–90-second randomized defaults are experimental; confirm behavior in play before tuning. |
| P2 | Cat customization and selection | The developer confirms the basic menu, cat selection and selected appearance handoff/persistence work. The active `BP_CatCharacter` applies the GameInstance material at BeginPlay. Death/restart and cross-launch persistence were not separately confirmed; full Continue/save persistence remains open. See [MenuSystem.md](MenuSystem.md). The intended 16 appearances still need four distinct looks. |
| P2 | Stealth and hazards | Prototype crouch/sneak, box hiding, distraction, short dog chases, safe routes around people and traffic, and adjustable detection/chase tuning. |
| P2 | Other cats and owner | Design optional social encounters and comic owner pursuits; verify heart loss and safe recovery behavior before implementation. |
| P3 | City expansion and navigation | Plan compact connected areas, shortcuts and backtracking. The main menu is now the game startup map; final gameplay world structure, level transitions and streaming architecture remain undecided. |
| P3 | Additional puzzles | Consider high window, sleeping dog, café terrace, automatic door, street crossing, territorial cat and playful kitten examples; no mandatory precision jumps or irreversible states. |
| P3 | Optional exploration | Scope rooftops, viewpoints, resting spots, collectibles, achievements and optional cat activities. |
| P3 | Story completion | Build the return-home sequence, pigeon release, owner reunion and post-story free exploration after the core slice works. |

## Prior investigation and unresolved decisions

- **Character foundation implemented 2026-12-09:** [CharacterFoundation.md](CharacterFoundation.md) records new editable normal/sprint speed, look sensitivity and grooming switch, the Enhanced Input sprint action and separate `/Game/Development/Maps/L_CatPlayground`. Blueprint compile and headless map structure checks ran; manual movement, controller, collision, camera and animation tests remain open. No tuning or capsule change was approved or made.

- **Read-only character audit, 2026-12-09:** [CharacterTechnicalAudit_20261209.md](CharacterTechnicalAudit_20261209.md) records current movement, camera, jump, animation, input, collision, grooming and health settings. Prioritize representative courtyard play tests and configurable tuning before implementing new traversal or fall-damage mechanics. These recommendations are not implementation approval.
- **Grooming setting correction:** Current inspected `BP_CatCharacter` defaults randomize between 30 and 90 seconds; the earlier 3090-second record is stale. Frequency remains experimental.

- **Investigated 2026-12-07:** `BP_ThirdPersonGameMode` uses `BP_CatCharacter`; `WBP_MainWindow` is the existing gameplay HUD, not a selection menu. The cat mesh has one `CartoonCat` slot; 12 color and 12 mobile materials were found. This predates the developer's 2026-12-09 confirmation of selection and appearance handoff. Animation continuity, death/restart and cross-launch persistence were not separately verified. See [AssetInventory.md](AssetInventory.md).
- **Map configuration:** `GameDefaultMap` now targets `/Game/Maps/MainMenuMap`; gameplay destination is `/Game/ThirdPerson/Maps/ThirdPersonMap`. The earlier `BudapestCourtyard` startup target was superseded. Validate the integrated startup flow and decide final gameplay world architecture later.
- **Design decisions pending:** Movement/fall thresholds, puzzle timing, checkpoint placement, save/reset and post-story world state, collectible scope, and how the remaining four cat appearances will be supplied.
