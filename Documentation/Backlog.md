# Backlog

All priorities are **provisional**. Entries are planned work or open investigations, **not approval to implement**. Design scope comes from [GameDesign.md](GameDesign.md); current implementation status is in [ProjectMemory.md](ProjectMemory.md).

| Priority | Item | Status and next question or step |
| --- | --- | --- |
| P0 | Character movement and input | Investigate existing `BP_CatCharacter` behavior in play; tune walk/sprint and keyboard, mouse and planned controller controls for the courtyard slice. |
| P0 | Camera and traversal | Prototype/validate adaptive camera, jump, climb, balance, landing visibility, forgiving ordinary falls and safe ledge behavior. Movement and fall parameters remain tunable. |
| P0 | Courtyard slice route | Validate the reported courtyard greybox and establish a readable balcony-to-tree-to-third-floor path with a return route. |
| P1 | Environmental interactions | Prototype meow, swat/push, scratch, object reset and contextual feedback; start with the pot/neighbor door interaction. |
| P1 | Pigeon guidance | Prototype visible movement, landing and directional cooing without a chase timer; consider optional cues/hints. |
| P1 | Courtyard puzzles | Test neighbor door timing, tree branches, landing geometry and route discovery; keep failures recoverable and completed routes reusable. |
| P1 | Checkpoints, lives and saving | Validate existing HUD/health behavior; design nine-heart loss/recovery, zero-heart checkpoint reset, autosave, Continue, optional manual saves, safe spawn and world-state persistence. Save/reset details remain unresolved. |
| P1 | Grooming tuning | Verify cancellation, sprint/jump exclusion and ledge transitions. Current 3090-second interval and GDD's 30–90-second suggestion are experimental. |
| P2 | Cat customization and selection | A separate menu with 12 coat choices and GameInstance handoff is integrated. The active `BP_CatCharacter` now applies the selected material at BeginPlay; its Blueprint compiled, but the menu-to-game appearance still needs visual play testing. See [MenuSystem.md](MenuSystem.md). The intended 16 appearances still need four distinct looks. Cross-launch selection and full Continue/save persistence remain open. |
| P2 | Stealth and hazards | Prototype crouch/sneak, box hiding, distraction, short dog chases, safe routes around people and traffic, and adjustable detection/chase tuning. |
| P2 | Other cats and owner | Design optional social encounters and comic owner pursuits; verify heart loss and safe recovery behavior before implementation. |
| P3 | City expansion and navigation | Plan compact connected areas, shortcuts and backtracking. The main menu is now the game startup map; final gameplay world structure, level transitions and streaming architecture remain undecided. |
| P3 | Additional puzzles | Consider high window, sleeping dog, café terrace, automatic door, street crossing, territorial cat and playful kitten examples; no mandatory precision jumps or irreversible states. |
| P3 | Optional exploration | Scope rooftops, viewpoints, resting spots, collectibles, achievements and optional cat activities. |
| P3 | Story completion | Build the return-home sequence, pigeon release, owner reunion and post-story free exploration after the core slice works. |

## Prior investigation and unresolved decisions

- **Investigated 2026-12-07:** `BP_ThirdPersonGameMode` uses `BP_CatCharacter`; `WBP_MainWindow` is the existing gameplay HUD, not a selection menu. The cat mesh has one `CartoonCat` slot; 12 color and 12 mobile materials were found. Runtime selection, persistence and animation continuity are untested. See [AssetInventory.md](AssetInventory.md).
- **Map configuration:** `GameDefaultMap` now targets `/Game/Maps/MainMenuMap`; gameplay destination is `/Game/ThirdPerson/Maps/ThirdPersonMap`. The earlier `BudapestCourtyard` startup target was superseded. Validate the integrated startup flow and decide final gameplay world architecture later.
- **Design decisions pending:** Movement/fall thresholds, puzzle timing, checkpoint placement, save/reset and post-story world state, collectible scope, and how the remaining four cat appearances will be supplied.
