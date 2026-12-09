# BP_CatCharacter technical audit — 2026-12-09

**Scope and evidence.** Read-only inspection of the live Unreal Editor's class defaults, component templates, Blueprint graphs, Enhanced Input assets, `ABP_Cat`, the gameplay HUD, project config, and the existing [asset inventory](AssetInventory.md). No gameplay session, collision course, controller play test, animation playback test, Blueprint compile, or asset change was performed. A separate hidden commandlet inspection could not complete cleanly because its local Zen/DDC cache had no writable node and existing GameFeatureData errors were reported; all values below come from successful read-only Unreal MCP queries unless marked as calculations or recommendations. The developer separately confirms the basic menu, cat selection, and selected appearance handoff work. Recommendations are proposals, not approved implementation.

**Active path.** `/Game/ThirdPerson/Maps/ThirdPersonMap` uses `/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode`, whose default pawn is `/Game/ThirdPerson/Blueprints/BP_CatCharacter`; its HUD is `/Game/Blueprints/UI/BP_CatVenture_HUD`. The pawn uses `/Game/CartoonCats/Cat/Meshes/Mesh_CartoonCat` and `/Game/Characters/Mannequins/Animations/ABP_Cat`. The separate `/Game/Blueprints/Character/BP_ThirdPersonCharacter` is not this gameplay pawn.

## 1. Movement and collision

**Implemented:** `IA_Move` calls `AddMovementInput` using controller yaw, right vector for X, forward vector for Y. Pitch is discarded for movement, so movement is camera/control-yaw relative on the horizontal plane. `bOrientRotationToMovement=true`, `bUseControllerDesiredRotation=false`, and the character does not copy controller yaw or pitch. Left Shift is a raw keyboard event: press stops the current montage, clears `IsLicking`, and sets `MaxWalkSpeed=500`; release sets `300`. BeginPlay sets `300`. There is no separate walk/run/sprint input tier or speed interpolation Blueprint; the animation blend space supplies visual walk, trot and fast run as actual ground speed changes. `IA_Move` cancels a lick montage and clears `IsLicking` on **Started**, while its Triggered path adds movement only if `IsLicking` is false.

| Setting on `BP_CatCharacter` | Current value |
| --- | ---: |
| `CharacterMovement.MaxWalkSpeed` class default / BeginPlay / Shift held | 500 / 300 / 500 cm/s |
| `MaxAcceleration` / `BrakingDecelerationWalking` | 1500 / 2000 cm/s² |
| `GroundFriction` / `bUseSeparateBrakingFriction` / `BrakingFriction` / `BrakingFrictionFactor` | 8 / true / 0 / 1 |
| `RotationRate.Yaw` | 500°/s |
| `MaxStepHeight` / `WalkableFloorAngle` | 45 cm / 44.77° |
| Capsule radius / half-height / full height | 35 / 90 / 180 cm |
| Capsule collision | `Pawn`, Query and Physics; overlaps enabled; Visibility ignored |
| Mesh collision | `CharacterMesh`, Query Only; Pawn, Visibility and Vehicle ignored |

**Limits and dependencies:** Speed changes are abrupt, although physical acceleration slows actual velocity changes. The 300/500 values are literal Blueprint node inputs, and the separate 500 component default is overridden at BeginPlay. The large 35 cm radius and 45 cm step can affect narrow ledges, gaps, stair edges, and apparent cat scale; no geometry/collision play test has established whether they do. A crouched speed of 300 and crouched half-height of 40 exist on the movement component, but no crouch/sneak event or call was found in the active character graph or mapping context: **not implemented**. Movement responsiveness cannot be judged without play testing. Slopes, stairs and uneven surfaces rely on default CharacterMovement floor/step behavior; no custom balance, surface adaptation, or narrow-platform logic was found.

**Recommendations:** **P0** play-test stop/start, turn and narrow landing behavior, then expose normal and fast speed, acceleration, braking and yaw rate as named tuning variables before changing values. This supports legible, forgiving cat-scale control. **P1** add crouch only if stealth routes need it, using imported `Anim_CartoonCat_Crouch_*_IP` and crouch idle/turn sequences; it depends on level clearances and an animation state in `ABP_Cat`. Existing `Walk_F_IP`, `Trot_F_IP`, `RunFast_F_IP` and directional variants support locomotion tuning. Do not equate the current Shift mode to a tested sprint feel.

## 2. Jumping, falling and traversal

**Implemented:** `IA_Jump` Started clears `IsLicking`, stops any montage with a 0.25 s blend, and calls `Jump`; Completed calls `StopJumping`. `JumpMaxHoldTime=0` and `JumpMaxCount=1`; there is no variable-height hold behavior. `CharacterMovement` uses `JumpZVelocity=700 cm/s`, `GravityScale=1.75`, `AirControl=0.35`, air-control boost 2 below 25 cm/s, `BrakingDecelerationFalling=1500`, `FallingLateralFriction=0`, `PerchRadiusThreshold=15 cm`, `PerchAdditionalHeight=40 cm`, and `bCanWalkOffLedges=true` (false while crouched). No fall-damage, ledge grab, climb, mantle, balance or checkpoint recovery logic was found in the active pawn graph.

**Calculated estimate, not a gameplay measurement:** If world gravity is the Unreal default 980 cm/s² and no map override applies, effective gravity is about 1715 cm/s². A 700 cm/s launch then peaks about **143 cm** above launch after **0.41 s**, with about **0.82 s** total airtime back to the same elevation. At a constant 300/500 cm/s horizontal speed this would cover roughly **245/408 cm**. Real distance changes with acceleration, air steering, collision, elevation and animation; world/map gravity and these distances were not measured in play.

**Limits and dependencies:** Ordinary falls currently have no observed heart-loss route, despite the GDD's proposed dangerous-fall rule. The 35 cm capsule radius, permissive walk-off and perch settings need physical checks on cat-scale ledges. The GDD's courtyard tree route may need staged jumps and reachable surfaces because the imported library has jump-up endings but no named continuous climb or hang animation. **P0** test jump range, land visibility, ledges, stairs and slopes on a representative route; tune exposed jump Z, gravity and air control only after those checks. **P1** prototype traversal with existing `Jump*`, `JumpUp{1..3}_end_*` and landing sequences, simple snap/IK or contextual jump logic where needed. Fall-damage thresholds, safe recovery and checkpoint rules depend on the health/save design and need explicit design approval.

## 3. Gameplay camera

**Implemented configuration:** The pawn has a spring arm 500 cm long, attached about 8.49 cm above the capsule origin; target and socket offsets are zero. The camera has a 90° field of view, zero local offset/rotation, and does not use pawn control rotation directly; the arm does. The arm inherits pitch/yaw/roll, uses `ECC_Camera` obstruction probing with a 12 cm probe and collision test enabled. Camera and rotation lag are both **disabled**; stored lag speeds are 10 but have no effect. `IA_Look` X and Y feed `AddControllerYawInput` and `AddControllerPitchInput`. The Mouse2D mapping negates Y. No Blueprint camera sensitivity, zoom, shoulder, landing look-ahead, pitch clamp, wall-specific mode, or vertical traversal framing logic was found.

**Limits and dependencies:** The arm should retract on a blocking camera trace, but wall, tight-space, jump and vertical framing quality remains untested. The wide FOV and 500 cm arm could make the cat small or hide landing detail; that is a risk, not an observed defect. **P0** test camera clearance, obstruction and landing visibility in the courtyard route, then expose distance, FOV and per-device sensitivity. **P1** consider adjustable framing or lag after testing; any adaptive behavior depends on traversal targets and collision geometry. No cat animation is required for camera changes.

## 4. Input and controls

**Implemented:** On controller change, the character adds `/Game/ThirdPerson/Input/IMC_Default` at priority 0 through the Enhanced Input local-player subsystem. `IA_Move` and `IA_Look` are Axis2D; `IA_Jump` and `IA_DamageTest` are Boolean. All four actions consume input. The mapping context's `defaultKeyMappings` (its separate live `mappings` array reads empty) contains:

| Action | Mappings |
| --- | --- |
| Move | W/A/S/D, arrow keys, gamepad left stick (radial dead zone 0.2; scalar 50 on X and Y) |
| Look | Mouse2D (Y negated), gamepad right stick (radial dead zone 0.2) |
| Jump | Space, gamepad bottom face button, Touch1 |
| Damage test | Q, calling the custom `TakeDamage` event |
| Fast movement | raw Left Shift key event, outside Enhanced Input |

`Config/DefaultInput.ini` also contains 0.07 sensitivity entries for MouseX, MouseY and Mouse2D and 0.25 legacy gamepad axis dead zones; how those legacy scales combine with Enhanced Input in a running session was not tested. No gamepad fast-move, crouch, interaction or remap action was found on the active pawn/context. The raw Shift binding and `IsInputKeyDown(LeftShift)` grooming check give keyboard behavior that gamepad cannot mirror. The left-stick scalar of 50 may saturate `AddMovementInput` and reduce analog speed control; confirm in play before changing it. **P0** consolidate fast movement into an Enhanced Input action, test mouse/gamepad sensitivity and analog movement, and document conflicts with menu/HUD input modes. This depends on the gameplay input design; no animation asset change is needed.

## 5. Animation and grooming

**Implemented architecture:** `/Game/Characters/Mannequins/Animations/ABP_Cat` caches Character and MovementComponent, then updates Velocity, horizontal GroundSpeed, `ShouldMove` when speed exceeds 3 cm/s, and `IsFalling`. Its Locomotion state machine switches between imported `Anim_CartoonCat_Idle_2` and `/Game/CartoonCats/Cat/Animations/BS_CatLocomotion` (idle at 0, `Walk_F_IP` at 150, `Trot_F_IP` at 300, `RunFast_F_IP` at 500 cm/s). The Main States machine has Locomotion, Jump (`JumpStart_place_IP`), Fall Loop (`JumpAir_horiz`) and Land (`JumpLand_F_IP`). The inspected jump transition checks falling plus vertical velocity above 100 cm/s. State transitions include configured blends from 0.10 to 0.40 s; Locomotion's idle/move blends are 0.20 and 0.30 s. The Land state result is linked directly to `JumpLand_F_IP`; an Apply Additive node and cached locomotion input are present but their output is disconnected. A Control Rig node is also disconnected from the final AnimGraph pose, so it does not currently provide visible IK. The final pose is Main States through `DefaultSlot` for montages. Runtime transition behavior was not observed.

The used idle, walk, trot, fast-run, jump-start, jump-air and landing sequences all report `bEnableRootMotion=false`; `ABP_Cat.RootMotionMode=RootMotionFromMontagesOnly`. The lick montage uses `DefaultSlot`, contains imported `Anim_CartoonCat_Lick`, lasts 6.875 s, and has 0.25 s in/out blends. The movement component, not these in-place sequences, drives locomotion.

**Grooming:** BeginPlay starts `PlayCatLickingAnimation`, which recursively waits a **random float between current class defaults 30 and 90 seconds**. The previously documented 3090-second value is stale for the inspected live defaults. After a wait it checks total velocity below 350 cm/s, Left Shift not held, and not falling. If eligible, it sets `IsLicking`, stops movement immediately, chooses a random montage from the one-entry `CatMontages` array, waits for `PlayAnimMontage`'s returned duration, clears the flag and schedules again. If ineligible, it schedules another full random wait. Move Started, Jump Started and Shift Pressed stop any playing montage with 0.25 s blend and clear `IsLicking`; the already-running Delay is not visibly cancelled. There is no explicit distance-to-ledge, movement-mode transition, damage/death, or gamepad fast-move check. The velocity gate allows grooming below 350 cm/s, including ordinary 300 cm/s movement, by design of the current graph.

**Limits/recommendations:** **P0** play-test grooming interruption and re-entry near edges, during input changes and after death; keep the interval experimental and expose eligibility thresholds as tuning data. **P1** review jump/land blend timing against actual jump trajectory, use existing `JumpAir_up*`, `JumpLand*` variants where useful, and consider directional locomotion or procedural foot placement only after observing foot slide/turn behavior. The imported crouch, turning and jump-up sequences listed in [AssetInventory.md](AssetInventory.md) are available but not connected to this active animation graph. All proposals must adapt this existing library; no custom cat animation is available.

## 6. Hearts, death, restart and appearance

**Partially implemented:** `BP_CatCharacter.Health` defaults to **9**. The custom `TakeDamage` event subtracts one unconditionally, broadcasts `OnHealthChanged`, then calls `CharacterDied` only when Health **equals zero**; `CharacterDied` broadcasts `OnDeath`. `Q` is the only damage caller found on the active character graph. No clamping, invulnerability, hazard/fall impact listener, death movement lock or automatic respawn was found there. Negative Health would not trigger the equality check again. The movement/animation graphs do not visibly handle death.

`/Game/Blueprints/UI/BP_CatVenture_HUD` creates `/Game/Blueprints/UI/WBP_MainWindow`. On Construct, the widget binds to `BP_CatCharacter.OnHealthChanged` and `OnDeath`. It has nine `Heart1`…`Heart9` images; a health update hides the image indexed by remaining Health and updates the number. On death it shows Restart/Quit, mouse cursor, and UI-only input. Restart opens `ThirdPersonMap` by name; it is a level reload, not a checkpoint respawn. No SaveGame-backed life/checkpoint reset was found in this path. The active pawn's BeginPlay reapplies a valid `SelectedCatMaterial` from `/Game/Blueprints/Core/BP_CatVentureGameInstance`, so same-process level reload should preserve the selected coat by code path; this specific death/restart scenario was not separately play-tested. Cross-launch appearance persistence remains unverified and a full save writer is absent. The developer confirms the basic menu, selection, and selected appearance handoff work.

**Recommendations/dependencies:** **P1** design and approve fall/other hazard damage, zero-heart handling, checkpoint recovery and persistence together; clamp health and update UI consistently. This depends on the intended GDD nine-lives model and future save/checkpoint system. Existing `Hit_*`, `Die_*` and landing sequences could support feedback, but their suitability and runtime integration have not been tested.

## 7. Configurability and priority

| Parameter | Currently editable in Unreal | Recommended next step |
| --- | --- | --- |
| Walking/running/fast speed | `MaxWalkSpeed` component default; 300/500 **literal graph values** override it | P0: exposed named normal/fast speed; define any third gait only after play test |
| Acceleration/deceleration, friction, turn rate | CharacterMovement component defaults | P0: keep editable, group tuning values; test before adjustment |
| Jump Z, gravity scale, air control, step/slope/perch | CharacterMovement component defaults | P0: keep editable; expose route-specific tuning only if needed |
| Fall damage thresholds | No observed implementation | P1: design configurable safe/danger thresholds with checkpoint rules |
| Camera distance/FOV, collision probe | Spring arm/camera component defaults | P0: expose player-facing distance/sensitivity only after framing test |
| Mouse/gamepad look sensitivity | Config/mapping modifiers, no pawn variable | P0: separate adjustable device settings and test actual response |
| Animation transition duration | `ABP_Cat` transition details (0.10–0.40 s) | P1: tune in the AnimBP after playback review; avoid global hardcode |
| Grooming frequency | `MinWaitForCatLick=30`, `MaxWaitForCatLick=90` Blueprint variables | P0: retain as experimental exposed defaults; make interruption/eligibility robust |

**Priority order for the courtyard slice:** (1) P0 measure movement, jump and camera on representative stairs, narrow platforms, walls and vertical landings; (2) P0 consolidate input and expose the existing literal speed/camera tuning; (3) P0 tune only from observed handling and ensure grooming never obstructs critical traversal; (4) P1 add staged jump traversal using imported animations if the route requires it; (5) P1 design fall damage and checkpoint recovery with the nine-heart system. None of these are approved implementation tasks merely by being listed here.
