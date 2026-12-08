# Backlog

All priorities are **provisional**. Entries are planned work or open investigations, **not approval to implement**. Design scope comes from [GameDesign.md](GameDesign.md); current implementation status is in [ProjectMemory.md](ProjectMemory.md).

| Priority | Item | Status and next question or step |
| --- | --- | --- |
| P0 | Character movement and input | Investigate existing `BP_ThirdPersonCharacter` behavior in play; tune walk/sprint and keyboard, mouse and planned controller controls for the courtyard slice. |
| P0 | Camera and traversal | Prototype/validate adaptive camera, jump, climb, balance, landing visibility, forgiving ordinary falls and safe ledge behavior. Movement and fall parameters remain tunable. |
| P0 | Courtyard slice route | Validate the reported courtyard greybox and establish a readable balcony-to-tree-to-third-floor path with a return route. |
| P1 | Environmental interactions | Prototype meow, swat/push, scratch, object reset and contextual feedback; start with the pot/neighbor door interaction. |
| P1 | Pigeon guidance | Prototype visible movement, landing and directional cooing without a chase timer; consider optional cues/hints. |
| P1 | Courtyard puzzles | Test neighbor door timing, tree branches, landing geometry and route discovery; keep failures recoverable and completed routes reusable. |
| P1 | Checkpoints, lives and saving | Validate existing HUD/health behavior; design nine-heart loss/recovery, zero-heart checkpoint reset, autosave, Continue, optional manual saves, safe spawn and world-state persistence. Save/reset details remain unresolved. |
| P1 | Grooming tuning | Verify cancellation, sprint/jump exclusion and ledge transitions. Current 3090-second interval and GDD's 30–90-second suggestion are experimental. |
| P2 | Cat customization and selection | Implemented in isolated menu branch with 12 desktop materials, array-length wrapping, preview actors and GameInstance handoff. Still needs visual and interactive playtesting, including gameplay material continuity and restart. Four additional appearances remain unresolved. See [MenuSystem.md](MenuSystem.md). |
| P2 | Stealth and hazards | Prototype crouch/sneak, box hiding, distraction, short dog chases, safe routes around people and traffic, and adjustable detection/chase tuning. |
| P2 | Other cats and owner | Design optional social encounters and comic owner pursuits; verify heart loss and safe recovery behavior before implementation. |
| P3 | City expansion and navigation | Plan compact connected areas, shortcuts and backtracking. Final startup map, world structure, level transitions and streaming architecture are undecided; current map configuration is intentionally temporary. |
| P3 | Additional puzzles | Consider high window, sleeping dog, café terrace, automatic door, street crossing, territorial cat and playful kitten examples; no mandatory precision jumps or irreversible states. |
| P3 | Optional exploration | Scope rooftops, viewpoints, resting spots, collectibles, achievements and optional cat activities. |
| P3 | Story completion | Build the return-home sequence, pigeon release, owner reunion and post-story free exploration after the core slice works. |

## Prior investigation and unresolved decisions

- **Menu validation still due:** Test mouse, keyboard and controller navigation; all buttons; camera framing and cat animations; Options; Start Game material handoff; gameplay systems and restart; 720p/1080p/1440p layouts. Continue stays disabled until a compatible save writer exists. Integrate the isolated branch only when the original editor can safely switch projects.

- **Investigated 2026-12-07:** `BP_ThirdPersonGameMode` uses `BP_ThirdPersonCharacter`; `WBP_MainWindow` is the existing gameplay HUD, not a selection menu. The cat mesh has one `CartoonCat` slot; 12 color and 12 mobile materials were found. Runtime selection, persistence and animation continuity are untested. See [AssetInventory.md](AssetInventory.md).
- **Map configuration:** The menu branch sets `GameDefaultMap=/Game/Maps/MainMenuMap` and keeps the editor on `ThirdPersonMap`. The old absent `BudapestCourtyard` target was an intentional earlier experiment. Final gameplay world architecture remains open.
- **Design decisions pending:** Movement/fall thresholds, puzzle timing, checkpoint placement, save/reset and post-story world state, collectible scope, and how the remaining four cat appearances will be supplied.
