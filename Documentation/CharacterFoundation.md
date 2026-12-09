# Character foundation and gameplay playground

Implemented 2026-12-09. Gameplay tuning values remain experimental. The existing main menu, selection, gameplay destination and startup map were not changed. The development map is separate and does not appear in the normal menu flow.

## Assets and implementation

| Asset | Change |
| --- | --- |
| `/Game/ThirdPerson/Blueprints/BP_CatCharacter` | Added editable `NormalMoveSpeed`, `SprintSpeed`, `LookSensitivity`, `bEnableGrooming`; grouped them with existing grooming variables. Replaced literal speed inputs with variables, gated initial grooming scheduling, and switched sprint to Enhanced Input. Look X/Y are multiplied by `LookSensitivity` (default 1). Existing appearance handoff, movement, jumping, HUD delegates and lick montage logic remain connected. |
| `/Game/ThirdPerson/Input/Actions/IA_Sprint` | New Boolean Enhanced Input action, no action triggers or modifiers. |
| `/Game/ThirdPerson/Input/IMC_Default` | Added `LeftShift` and `Gamepad_LeftThumbstick` mappings for `IA_Sprint`; retained the 15 existing mappings. |
| `/Game/Development/Maps/L_CatPlayground` | Separate development-only greybox map, with `BP_ThirdPersonGameMode`, safe `PlayerStart`, measured stations, connecting walkways, three existing Urban Street reference meshes, and basic lighting. |

`IA_Sprint.Started` sets `bIsSprinting`, interrupts grooming as the former Shift event did, and sets `MaxWalkSpeed` to `SprintSpeed`. Completed or Canceled clears the state and restores `NormalMoveSpeed`. The grooming eligibility check now uses `bIsSprinting`, so the new gamepad binding follows the same exclusion. `bEnableGrooming=false` prevents the initial grooming timer from starting when the pawn begins play; it is intended as an editor/class-default toggle, not a live runtime on/off service.

## Adjustable defaults

Select `/Game/ThirdPerson/Blueprints/BP_CatCharacter` and use **Class Defaults** or a placed pawn instance. For built-in components, select **CharacterMovement**, **CameraBoom** or **FollowCamera** in the Components panel. The new variables are grouped under **Movement**, **Camera** and **Cat Behaviour**; the built-in component values retain Unreal's component categories. No duplicate variables were introduced for built-in movement, jump or camera component settings.

| Category | Parameter and where to edit | Current default |
| --- | --- | ---: |
| Movement | `NormalMoveSpeed` on pawn | 300 cm/s |
| Movement | `SprintSpeed` on pawn | 500 cm/s |
| Movement | CharacterMovement `MaxAcceleration` | 1500 cm/s² |
| Movement | CharacterMovement `BrakingDecelerationWalking` | 2000 cm/s² |
| Movement | CharacterMovement `GroundFriction` | 8 |
| Movement | CharacterMovement `RotationRate.Yaw` | 500°/s |
| Jumping | CharacterMovement `JumpZVelocity` | 700 cm/s |
| Jumping | CharacterMovement `GravityScale` | 1.75 |
| Jumping | CharacterMovement `AirControl` | 0.35 |
| Camera | CameraBoom `TargetArmLength` | 500 cm |
| Camera | FollowCamera `FieldOfView` | 90° |
| Camera | CameraBoom `bEnableCameraLag` / `CameraLagSpeed` | false / 10 (speed inactive) |
| Camera | CameraBoom `bEnableCameraRotationLag` / `CameraRotationLagSpeed` | false / 10 (speed inactive) |
| Camera | Pawn `LookSensitivity` multiplier for both look axes/devices | 1.0 |
| Cat Behaviour | `MinWaitForCatLick` / `MaxWaitForCatLick` | 30 / 90 seconds, randomized |
| Cat Behaviour | `bEnableGrooming` | true |

The inherited CharacterMovement `MaxWalkSpeed` class value is 500, but BeginPlay sets the active normal value from `NormalMoveSpeed=300`. Change the named pawn variables for normal/sprint speed, not the inherited component's `MaxWalkSpeed`, to avoid a misleading edit. Existing Mouse2D sensitivity also has a 0.07 entry in `Config/DefaultInput.ini`; `LookSensitivity=1` preserves current look behavior. The gamepad right stick retains its existing 0.2 radial dead zone. No movement, jump, camera or grooming value was rebalanced.

## Playground layout and measurements

Open `/Game/Development/Maps/L_CatPlayground` from the Content Browser when you want to test; its World Settings override `/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode`, whose default pawn is `BP_CatCharacter`. The map does not replace `/Game/Maps/MainMenuMap` as startup or `/Game/ThirdPerson/Maps/ThirdPersonMap` as the menu destination. The safe `PlayerStart_Safe` is on the open movement floor. Actors are grouped in `CatPlayground/00_*` and numbered station folders in the Outliner; each station can be expanded independently. Measurements below are in Unreal centimetres. Labels and greybox solids identify each test; imported Urban Street meshes are visual references, not verified collision routes.

| Station | Layout / measurement |
| --- | --- |
| `01_Movement` | 1800 × 1800 floor; distance markers at 0, 150, 300, 500, 1000 cm. |
| `02_JumpHeight` | Platform tops at 50, 100, 150, 200 cm. |
| `03_JumpGaps` | Four same-height launch/landing lanes with 150, 250, 350, 450 cm clear edge-to-edge gaps; lower floor catches misses. |
| `04_NarrowBeams` | 900 cm long beams, 50, 70, 100 cm wide, top 130 cm; entry and exit pads. |
| `05_BalconyAC` | 100 cm balcony deck with greybox rails; three air-conditioner-sized stepping platforms at 100, 120, 140 cm tops. Existing `SM_balcony_01` and `SM_air_conditioner_01` are placed as references. |
| `06_StairsRamps` | Five 20 cm risers to 100 cm; approximate 15° ramp and 100 cm landing. Existing `SM_stairs_01` is a reference. |
| `07_ClearanceCamera` | Corridors 80, 120, 200 cm wide, with ceilings 100, 150, 200 cm above the floor respectively. Narrow walls also test spring-arm retraction. |
| `08_DropsLanding` | Platform tops at 100, 200, 300, 500 cm above a catching floor, for landing visibility and future fall-damage measurements. Fall damage is **not** implemented. |
| `09_FutureInteractions` | Open 1800 × 1800 floor with three low pedestals reserved for later interaction tests; no interaction mechanic added. |

Ground-level connectors join the stations. The height/gap/drop tests intentionally include configurations beyond the theoretical current jump range so they can reveal limits; they are not claims of reachability. Elevated platforms do not yet have dedicated access ramps to every top. Use a manual play test to determine which can be reached naturally.

## Collision evaluation

`/Game/CartoonCats/Cat/Meshes/Mesh_CartoonCat` reports asset-space bounds origin `(0, -8.28, 21.99)` and box extents `(9.60, 38.59, 21.98)` cm. Thus its reference-pose bounding box is approximately **19.2 × 77.2 × 44.0 cm**. The pawn's mesh is scale `(1,1,1)`, rotated yaw 270°, and offset `(0,0,-89)` cm relative to the capsule. After that rotation, the long axis is approximately along the pawn's X axis. The mesh bottom is about **-89 cm**, closely aligned with the capsule bottom at **-90 cm**. Its visible top is about **-45 cm** relative to capsule center, leaving roughly **135 cm of capsule above the reference-pose mesh**. The capsule is radius **35 cm**, half-height **90 cm**, full height **180 cm**.

This capsule is much taller and wider than the reference-pose cat silhouette. It can block apparently passable low routes, alter wall/camera clearance, and make narrow-platform foot placement feel inconsistent. The 80/120/200 cm test corridors and 100/150/200 cm ceiling tests are intended to expose this. Bounds do not capture every animation pose or tail sweep, so no collision change is made here. A **provisional comparison candidate** for later testing is radius 25 cm and half-height 50 cm, with mesh Z offset adjusted to about -49 cm to keep feet near the capsule bottom. This is not a committed value: test animation extrema, steps, slopes, railings, collision penetration, camera framing and selected coats before approving any capsule/offset change.

## Validation and manual tests

**Checks actually run:** `BP_CatCharacter` compiled through Unreal MCP with warnings treated as errors and was saved clean. Read-back confirmed the new defaults, the `IA_Sprint` event connections, the existing BeginPlay appearance function and normal-speed/grooming links. `IA_Sprint` is Boolean with empty trigger/modifier arrays; `IMC_Default` has 17 mappings, including the two new nonconflicting sprint keys. A separate hidden Unreal commandlet created and reloaded `L_CatPlayground`: it reported 116 actors, one PlayerStart, all expected station labels, connected ground walkways, the existing gameplay GameMode and a successful map save. That commandlet returned exit code 1 because of local Zen/DDC and pre-existing GameFeatureData errors despite reporting successful map checks. The already-open Editor remained on `ThirdPersonMap`; no visible PIE or gameplay session was started. No visual layout, character feel, controller input, collision or animation playback test was performed.

**Recommended manual pass:** Open the playground, Play in Editor when convenient, then check (1) normal and Shift/gamepad left-stick-click speed and release, (2) look sensitivity at 1 on mouse and controller, (3) grooming with the toggle on/off and interruption by movement, jump and sprint, (4) distance markers and each jump/gap lane, (5) beam and railing collision, (6) stairs/ramp footing, (7) corridor and low-ceiling blocking plus wall camera retraction, (8) elevated landing visibility and harmless drops, and (9) selected appearance after entering a gameplay map. Record actual measured outcomes before changing tuning or collision values.
