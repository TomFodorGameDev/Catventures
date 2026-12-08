# Cat Ventures game design document

Source: `Cat_Ventures_GDD_Clean.docx`, version 1.2, preproduction. This Markdown version preserves the design and its **proposed** labels. It describes intended gameplay, not verified Unreal implementation. The current 3090-second grooming interval is experimental; grooming frequency is subject to playtesting. See [ProjectMemory.md](ProjectMemory.md) for verified and reported production status.

## 1. Game overview

A house cat spots a pigeon from a second-floor balcony and follows it into the city. Balconies become bridges, air conditioners become stepping stones, and ordinary household objects become tools for mischief. What begins as a hunt becomes a playful adventure through an unfamiliar world, ending with a quiet return home.

- **Genre:** Single-player 3D adventure with light platforming, exploration, stealth and environmental puzzles.
- **Audience:** Casual players who enjoy animal adventures, exploration and approachable puzzles.
- **Duration:** 3–4 hours for the main story; optional exploration may extend playtime.
- **Platforms:** Windows PC first, with keyboard/mouse and controller support planned. Potential console release later.
- **Setting:** A compact, fictional city inspired by Budapest, adapted to the purchased stylized urban assets.

### Distinctive appeal

A vertical urban playground at cat scale, where everyday feline behavior solves puzzles. A playful pigeon rivalry gives the adventure direction while a freely revisitable city rewards curiosity.

### Design pillars

- **Be a cat.** The cat’s size, agility, curiosity and mischief define movement and interaction.
- **Freedom to wander.** The pigeon gives direction, not a deadline. Detours and return visits are part of the adventure.
- **Feline problem-solving.** Use everyday objects, animal behavior and spatial reasoning rather than conventional keys and switches.
- **Challenge without frustration.** Reward observation and experimentation. Failure should be brief, readable and recoverable.
- **A journey home.** Build a playful rivalry with the pigeon and an emotional connection to the owner.

### Confirmed animation production constraint

Cat Ventures must be designed around the existing imported cat animation library. There is no production capacity to create or commission new custom cat animations. Prioritize reuse through animation blending, montages, playback speed adjustments, IK and procedural adjustments where practical. Combine available motion with Blueprint logic, physics and sound effects to express different interactions. Shape traversal, environmental puzzles and character encounters around animations that exist; if a proposed mechanic needs an unavailable animation, use an alternative gameplay approach with existing assets. Keep the animation system simple and maintainable. The [asset inventory](AssetInventory.md) records verified filenames and gaps; availability does not itself prove a sequence works in gameplay.

## 2. Core gameplay

### Gameplay loop

Follow a visual or audio clue, read the environment, choose a route, use a cat ability to overcome an obstacle, and reach the next encounter. Alternate relaxed exploration and discovery with puzzles, short pursuits and recovery moments. The pigeon waits or reappears at story locations; wandering off never fails the chase.

### Player abilities

- **Traversal:** Walk, sprint, jump, climb and balance. Slightly exaggerated feline agility supports accessible platforming.
- **Interactions:** Meow to attract attention, swat or push objects, scratch surfaces, crouch and sneak, and hide inside boxes.
- **Camera:** Adaptive third-person framing. Keep the cat, intended landing surface and nearby hazards visible, particularly in tight spaces and at height.
- **Cat behavior:** The source GDD proposes random grooming at 30–90 second intervals during normal walking, never while sprinting or jumping. Test cancellation on input and transitions near ledges. **This frequency is a design tuning candidate, not a finalized requirement; the current 3090-second value is experimental.**

### Pigeon and guidance

The pigeon is a playful rival, not a timer. It lands within sight, reacts to the approaching cat and moves between story locations. Directional cooing and visible movement lead the player onward. Optional visual sound cues or hints can help players who lose the trail.

### Encounters

- **Dogs:** Short chases and stealth encounters. Escape through narrow gaps, hide, distract or take another route.
- **People and traffic:** Readable movement patterns create opportunities to pass safely. Avoid graphic injury.
- **Owner:** Occasional comic pursuits. Capture costs one heart and triggers a humorous escape or safe recovery. The owner remains a caring character, not a villain.
- **Other cats:** Social interactions and optional activities. Proposed behaviors include friendly greetings, territorial encounters and play.

## 3. World and story

A connected city with two-way traversal between unlocked areas. Story progression opens new routes; returning to earlier locations does not reset completed encounters. The world remains accessible after the ending. Streaming and map boundaries are implementation decisions. **The final startup map, world structure, level transitions and streaming architecture are unresolved.**

### Story progression

1. **The Great Escape:** A pigeon lands near the second-floor balcony. Learn basic movement and swatting by knocking over an object, prompting a neighbor to open their door. The opened door provides a route to the courtyard tree; branches lead to the third floor.
2. **Above the City:** Follow the pigeon out of the building and descend through terraces, balconies, ledges and air-conditioning units. Develop jump judgment, climbing and route selection.
3. **The Big World:** Explore streets and courtyards, combining traversal, mischief and stealth. Dogs, traffic, people and neighborhood cats bring variety to the pursuit.
4. **The Chase Home:** The pigeon circles back toward the cat’s neighborhood. Combine previously learned abilities in a final sequence, with the owner closing in.
5. **Home Again:** The cat finally corners the pigeon, then lets it go. The owner arrives and they walk home together. Free exploration continues after the story.

### World design

The courtyard tree anchors navigation. Give each area a distinct silhouette and identity through plants, laundry, shopfronts and architecture. Build shortcuts and return routes alongside the main path. Keep the playable city compact and dense rather than large and empty.

### Optional exploration

Hidden rooftops, viewpoints, resting spots, collectibles, achievements, cat encounters and optional puzzles. Reward curiosity with new routes, amusing reactions, scenic discoveries and optional achievements. No optional activity is required for story completion.

## 4. Puzzle design

Introduce an ability safely, vary its use, then combine it with another ability. The player should understand the obstacle and recognize possible solutions from the environment. Offer alternate routes where they add meaningful choice.

### Puzzle examples (proposed)

- **Neighbor’s door / Noise:** Swat a pot to attract the neighbor. The opened door creates a route to the tree. Test door timing and landing geometry.
- **Courtyard tree / Traversal:** Read the branch layout and climb to the third floor. Provide visible landing points and a return route.
- **High window / Manipulation:** Push a box beneath a sill to reach an otherwise inaccessible window.
- **Sleeping dog / Stealth:** Sneak past, hide in a box or knock an object away from the desired route to distract the dog.
- **Café terrace / Observation:** Watch the waiter’s routine and pass beneath tables, or climb above the busy route.
- **Automatic door / Timing:** Follow a customer through an opening door. Missed opportunities repeat.
- **Street crossing / Timing:** Read traffic patterns and cross during a safe interval, or use a sheltered bypass.
- **Territorial cat / Social:** Find a way around a guarded route or discover an optional interaction that opens a passage.
- **Playful kitten / Optional:** Swat a toy toward a kitten and discover a playful response or hidden spot.

### Puzzle requirements

No mandatory precision jumps, irreversible puzzle states or obscure solutions. Reset misplaced objects when needed. Completed routes must remain usable for backtracking.

Apply the confirmed animation constraint to every puzzle example above. For instance, a sound-trigger puzzle can use an existing paw motion with object physics and sound, or another interaction supported by the available animations; a traversal route can favor jumps and reachable surfaces if continuous climbing cannot be expressed convincingly. These are design alternatives, not implemented mechanics.

## 5. Systems and scope

### Lives, checkpoints and saving

Nine hearts represent nine lives, with no separate health bar. Serious hazards, dangerous falls and owner capture cost one heart. Ordinary falls are forgiving. Recover nearby after an individual failure; at zero hearts, return to the last checkpoint with nine restored. Preserve completed story progress.

**Proposed save model:** Autosave at checkpoints and story milestones, Continue from the main menu, and manual saving at safe locations. Persist cat selection, lives, progression, completed puzzles and discoveries. Restore a safe player position and consistent world state.

### Presentation and customization

Select from 16 intended cat appearances, subject to verification of imported variants. Cosmetic-only differences are proposed to keep traversal consistent. Use a compact lives HUD and contextual prompts. Proposed assists: camera sensitivity, visual sound cues and forgiving jump assistance. The current inventory verifies 12 numbered color variants, not 16; see [AssetInventory.md](AssetInventory.md).

### Art and audio direction (proposed)

Stylized European streets, warm colors, expressive animals and playful environmental details. Directional cooing, traffic, barking, cat vocalizations and city ambience support navigation and hazard awareness; music follows the shift from mischief to a quiet reunion.

### First playable milestone

Build the **courtyard escape vertical slice**: movement, adaptive camera, jumping and climbing, object interaction, neighbor reaction, pigeon guidance, tree traversal and checkpoint recovery. Test whether new players can find the route, understand the door puzzle and recover from falls without external instruction. Expand the city only after this sequence works.

### Current production status in the source GDD

The source describes an existing Unreal prototype with a courtyard greybox, basic cat controller, nine-heart HUD and timed grooming as reported working, plus purchased cat animation and urban environment packs. Audit existing systems before changing them. For the latest verified versus reported status, use [ProjectMemory.md](ProjectMemory.md).

### Initial release boundaries (proposed)

No traditional combat, complex inventory, skill trees, multiplayer, procedural city generation, complex quest management, full city simulation or mandatory grinding.

### Open design items

Tune movement and fall thresholds, chapter pacing, puzzle timing, checkpoint placement and collectible scope through playtesting. Resolve save/reset behavior and post-story world state before expanding content.
