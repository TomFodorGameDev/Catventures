# Asset inventory

Last targeted audit: 2026-12-09; pack inventory: 2026-12-08. Asset paths below use Unreal's `/Game/...` form. The 2026-12-08 pack inventory used asset filenames and sampled read-only Unreal asset registry tags; it did not test animation playback, mesh collision, scale, placement or gameplay behavior.

## Integrated main menu assets

The original project now contains `/Game/Maps/MainMenuMap`, `/Game/Blueprints/Menu/BP_IntegratedMainMenuGameMode`, `/Game/Blueprints/Menu/BP_CatMenuPlayerController`, `/Game/Blueprints/Menu/BP_MenuCatPreview`, `/Game/Blueprints/Menu/WBP_CatMenu`, and `/Game/Blueprints/Menu/Animations/AM_MenuCat_Idle_2`. The menu uses the existing `/Game/Blueprints/Core/BP_CatVentureGameInstance`, `/Game/Blueprints/Character/BP_ThirdPersonCharacter`, and `/Game/Assets/CartoonCats/Cat/Materials/M_CartoonCat_color_{1..12}`. The prior `/Game/Blueprints/GameModes/BP_MainMenuGameMode` remains in the project but is not assigned to the integrated map. Headless checks verified asset references and map actors; visual appearance and interactive flow were not tested. See [MenuSystem.md](MenuSystem.md).

## Character and gameplay UI

**2026-12-09 foundation:** `/Game/ThirdPerson/Input/Actions/IA_Sprint` is a new Boolean Enhanced Input action, mapped in `/Game/ThirdPerson/Input/IMC_Default` to Left Shift and gamepad left-stick click. `/Game/Development/Maps/L_CatPlayground` is a separate development map using the existing gameplay GameMode; see [CharacterFoundation.md](CharacterFoundation.md). Its three imported Urban Street reference meshes are `/Game/Urban_Street/meshes/building/SM_balcony_01`, `/Game/Urban_Street/meshes/props/SM_air_conditioner_01` and `/Game/Urban_Street/meshes/building/SM_stairs_01`.

The active `/Game/CartoonCats/Cat/Meshes/Mesh_CartoonCat` reference-pose bounding box is approximately 19.2 × 77.2 × 44.0 cm at scale 1. `BP_CatCharacter` rotates it 270° yaw and offsets it -89 cm vertically inside a 35 cm radius, 90 cm half-height capsule. These are inspected asset/component dimensions, not a gameplay collision test.

**Active animation use, inspected 2026-12-09:** `/Game/Characters/Mannequins/Animations/ABP_Cat` uses `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_Idle_2`, `/Game/CartoonCats/Cat/Animations/BS_CatLocomotion` (samples `Idle_2`, `Walk_F_IP`, `Trot_F_IP`, `RunFast_F_IP`), `Anim_CartoonCat_JumpStart_place_IP`, `Anim_CartoonCat_JumpAir_horiz`, and `Anim_CartoonCat_JumpLand_F_IP`. The active `BP_CatCharacter` has one lick montage, `/Game/CartoonCats/Cat/Animations/Montages/AM_Anim_CartoonCat_Lick_Montage`, containing `Anim_CartoonCat_Lick`. The used sequences checked have root motion disabled. The animation graph and references were inspected, not visually played. See [CharacterTechnicalAudit_20261209.md](CharacterTechnicalAudit_20261209.md).

| Asset | Observed role |
| --- | --- |
| `/Game/ThirdPerson/Blueprints/BP_CatCharacter` | Default player pawn; cat mesh, input, health/death, licking behavior. |
| `/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode` | Default pawn: `BP_CatCharacter`; HUD: `BP_CatVenture_HUD`. |
| `/Game/Characters/Mannequins/Animations/ABP_Cat` | Animation class on the character mesh component. |
| `/Game/Blueprints/UI/BP_CatVenture_HUD` | Creates `WBP_MainWindow` at BeginPlay. |
| `/Game/Blueprints/UI/WBP_MainWindow` | Gameplay health and restart/quit widget, not a selection menu. |

## CartoonCats

| Asset/path | Observed role |
| --- | --- |
| `/Game/CartoonCats/Cat/Meshes/Mesh_CartoonCat` | Skeletal mesh used by `BP_CatCharacter`; one material slot named `CartoonCat`. |
| `/Game/CartoonCats/Cat/Meshes/Mesh_CartoonCat_LowPoly` | Additional cat mesh asset; not observed on the default character. |
| `/Game/CartoonCats/Cat/Materials/M_CartoonCat_color_{1..12}` | Twelve numbered color materials; candidate selectable looks. |
| `/Game/CartoonCats/Cat/Materials/M_CartoonCat_mobile_{1..12}` | Twelve corresponding mobile materials; not counted as four more distinct looks. |
| `/Game/CartoonCats/Cat/Animations/` | Cat animation assets, including locomotion blends and licking montage. The active character animation class is `ABP_Cat` above. |

No `M_CartoonCat_color_13` through `_16` assets were found. Whether four other distinct appearances can be assembled from existing assets has not been established.

## Cat animation pack — verified filenames

There are 182 `.uasset` files under `/Game/CartoonCats/Cat/Animations/`: 178 `Anim_CartoonCat_*` sequences, three `BS_*` blend spaces and one licking montage. Expand each braced name/range in the table under **`/Game/CartoonCats/Cat/Animations/`** to obtain exact asset paths, unless a different path is written. For example, `Anim_CartoonCat_Walk_{F,B,L,R,BL,BR}_{RM,IP}` means each named direction with each named suffix. These are asset availability claims, not claims that `ABP_Cat` uses them.

| Gameplay purpose | Available asset names at the path above |
| --- | --- |
| Movement and locomotion | `Anim_CartoonCat_Walk_{F,B,L,R,BL,BR}_{RM,IP}`; `Anim_CartoonCat_Trot_{F,L,R}_{RM,IP}`; `Anim_CartoonCat_Run_{F,L,R}_{RM,IP}`; `Anim_CartoonCat_RunFast_{F,L,R}_{RM,IP}`; `Anim_CartoonCat_Turn_{L,R}_{RM,IP}`; `Anim_CartoonCat_Turn180_{L,R}_{RM,IP}`; `BS_CatLocomotion`, `BS_CatLocomotion_Clean`, `BS_IdleWalkRun`. |
| Jumping, landing and falling | `Anim_CartoonCat_Jump_{F,Place,Run}_{RM,IP}`; `Anim_CartoonCat_JumpStart_{F,Down}_{RM,IP}`, `Anim_CartoonCat_JumpStart_place_{RM,IP}`, `Anim_CartoonCat_JumpStart_Up`; `Anim_CartoonCat_JumpAir_{up,up_F,low,low_F,high,high_F,horiz}`; `Anim_CartoonCat_JumpLand`, `Anim_CartoonCat_JumpLand_Place`, `Anim_CartoonCat_JumpLand_F_{RM,IP}`. No asset named as a dedicated falling or fall-recovery sequence was found. |
| Climbing and ledge traversal | `Anim_CartoonCat_JumpUp{1,2,3}_end_{RM,IP}` suggests three jump-up endings. No named continuous climb, hang, shimmy or ledge-grab sequence was found; suitability for a climb system requires animation review. |
| Crouching and sneaking | `Anim_CartoonCat_Crouch_{F,B,L,R,BL,BR}_{RM,IP}`; `Anim_CartoonCat_CrouchTurn_{L,R}_{RM,IP}`; `Anim_CartoonCat_CrouchIdle_start`, `Anim_CartoonCat_CrouchIdle_loop_{1,2}`, `Anim_CartoonCat_CrouchIdle_end`. No separately named sneak animation; crouch movement is the candidate. |
| Paw interaction, scratching and pushing | `Anim_CartoonCat_SharpenClaws_{Horiz,Vert}`, `Anim_CartoonCat_Scratching`; `Anim_CartoonCat_Attack_{F,L,R,Series,down}`, `Anim_CartoonCat_Attack_Crouch_{RM,IP}`. These may supply paw motion, but no dedicated swat, push, object-contact or interaction animation was named; attack motion is not verified as suitable for those actions. |
| Grooming and idle | `Anim_CartoonCat_Lick`; `/Game/CartoonCats/Cat/Animations/Montages/AM_Anim_CartoonCat_Lick_Montage`; `Anim_CartoonCat_Idle_{1..8}`; `Anim_CartoonCat_Sit_{start,end}`, `Anim_CartoonCat_Sit_loop_{1..4}`; `Anim_CartoonCat_Lie_belly_{start,end}`, `Anim_CartoonCat_Lie_belly_loop_{1..3}`, `Anim_CartoonCat_Lie_belly_sleep_{start,end}`, `Anim_CartoonCat_Lie_belly_sleep`; `Anim_CartoonCat_Lie_side_{start,end}`, `Anim_CartoonCat_Lie_side_loop_{1..2}`, `Anim_CartoonCat_Lie_side_sleep_{start,end}`, `Anim_CartoonCat_Lie_side_sleep`; `Anim_CartoonCat_Lie_back_sleep_{start,end}`, `Anim_CartoonCat_Lie_back_sleep`; `Anim_CartoonCat_Trans_{Sit_LieBelly,Sit_LieSide,LieBelly_Sit,LieSide_Sit}`. |
| Social interactions and vocalization | `Anim_CartoonCat_Caress_{idle,lie,sit}`; `Anim_CartoonCat_Co_attack_{F,L,R,Series}` and `Anim_CartoonCat_Co_Hit_{F,M}` (names suggest paired combat rather than friendly social behavior). No named meow, purr, hiss or other vocalization animation was found. |
| Other available actions | `Anim_CartoonCat_Swim_{F,B,L,R,BL,BR}_{RM,IP}`, `Anim_CartoonCat_Swim_Enter_{RM,IP}`, `Anim_CartoonCat_Swim_Turn{L,R}_{RM,IP}`, `Anim_CartoonCat_Swim_Idle`; `Anim_CartoonCat_EatDrink_{start,end}`, `Anim_CartoonCat_Eating`, `Anim_CartoonCat_Drinking`, `Anim_CartoonCat_Defecate`; `Anim_CartoonCat_Hit_{F,B,M}`, `Anim_CartoonCat_Die_{L,R}`, `Anim_CartoonCat_Combat_{start,loop,end}`, `Anim_CartoonCat_Combat_Die_{L,R}`. |

**Root motion, sampled property verification:** Unreal asset registry tags report `bEnableRootMotion=True` for `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_Walk_F_RM`, `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_JumpStart_F_RM`, `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_Crouch_F_RM` and `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_JumpUp1_end_RM`. Matching sampled `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_Walk_F_IP`, `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_Crouch_F_IP` and `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_JumpUp1_end_IP` report `False`; so do `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_Lick` and `/Game/CartoonCats/Cat/Animations/Anim_CartoonCat_SharpenClaws_Vert`. The `_RM`/`_IP` suffix pattern is consistent with those samples, but properties of every variant and actual root displacement were not individually checked. The sampled sequences use `/Game/CartoonCats/Cat/Meshes/SM_CartoonCat` as skeleton. Which pack sequences the active `/Game/Characters/Mannequins/Animations/ABP_Cat` references remains unverified.

## Urban Street environment pack — verified filenames

The imported pack contains 364 files (362 `.uasset` files and two `.umap` files), including 206 static mesh `.uasset` files across `meshes/building`, `meshes/props`, `meshes/plants` and `meshes/trees`. Unless written in full, expand the stated subfolder and each braced name/range under **`/Game/Urban_Street/meshes/`** to obtain exact asset paths. Subsequent unprefixed `SM_*` names in a row use the most recently stated subfolder. File presence does not verify usable collision, cat-scale dimensions, movable components or interaction behavior.

| Category | Available assets and paths |
| --- | --- |
| Modular building components | `building/SM_building_A_part_{01..04}`, `SM_building_B_part_{01..02}`, `SM_building_C_part_{01..03}`, `SM_building_D_part_{01..06}`, `SM_building_E_part_{01..04}`, `SM_building_F_part_{01..03}`, `SM_building_G_part_{01..03}`; `building/SM_wall_{01..04}`, `SM_wall_panel_{01..02}`, `SM_block_{01..03}`, `SM_column_{01..11}`, `SM_column_bottom_{01..02}`, `SM_column_corner_{01..03}`, `SM_border_{01..06}`, `SM_border_block_01`, `SM_border_corner_{01..02}`, `SM_border_top_{01..03}`, `SM_border_top_corner_01`, `SM_building_arch_{01..02}`, `SM_floor_01`, `SM_floor_sidewalk_{01..04}`. All names following a `building/` prefix remain in that folder. |
| Roofs and balconies | `building/SM_building_roof_part_01`, `SM_balcony_{01..02}`, `SM_canopy_01`, `SM_canopy_cap_01`, `SM_border_canopy_01`, `SM_border_canopy_cap_01`, `SM_border_canopy_corner_01`, `SM_window_canopy_01`. No broader dedicated roof kit was identified by filename. |
| Doors and windows | `building/SM_door_{01..06}`, `building/SM_doorway_01`, `building/SM_wall_door_{01..08}`, `building/SM_window_{01..03}`, `building/SM_wall_window_{01..15}`, `building/SM_wall_window_cashier_01`. These are meshes; opening behavior was not verified. |
| Potential climbing and traversal surfaces | `building/SM_fire_escape_01`, `building/SM_stairs_{01..03}`, `building/SM_stair_railings_{01..03}`, `building/SM_fence_{01..02}`, `building/SM_metal_construction_01`; `props/SM_air_conditioner_{01..02}`, `props/SM_drain_pipe_{01..04}`, `props/SM_pipe_01`; `/Game/Urban_Street/blueprints/BP_drain_pipe_spline_01`, `BP_pipe_spline_01`, `BP_sidewalk_spline_01` (same `/Game/Urban_Street/blueprints/` path). Traversability and spline behavior need inspection. |
| Street furniture | `props/SM_bench_{01..04}`, `SM_bus_stop_01`, `SM_road_barrier_{01..02}`, `SM_road_sign_{01..04}`, `SM_sign_board_{01..18}`, `SM_street_lamp_{01..02}`, `SM_traffic_cone_01`, `SM_traffic_light_{01..02}`, `SM_fire_hydrant_01`, `SM_trash_can_{01..02}`, `SM_trash_container_01`, `SM_manhole_cover_{01..03}`, `SM_speed_bump_01`, `SM_tree_pit_border_01`. |
| Vehicles | No vehicle mesh was found under `/Game/Urban_Street/meshes/`. Traffic or parked-car scenes would need other assets or later creation. |
| Vegetation | `plants/SM_bush_01`, `SM_flower_01`, `SM_grass_01`; `trees/SM_tree_{01..02}`; `props/SM_plant_pot_{01..03}`, `SM_plant_pot_bush_01`, `SM_plant_pot_flower_01`. Branch geometry and climb suitability are unverified. |
| Interior and café furniture | `props/SM_bar_chair_01`, `SM_bar_counter_01`, `SM_table_01`, `SM_couch_01`, `SM_food_showcase_01`, `SM_shop_fridge_01`, `SM_cash_register_01`, `SM_ceiling_fan_01`, `SM_ceiling_lamp_{01..02}`, `SM_digital_menu_board_01`, `SM_wall_clock_01`. |
| Potential interactive puzzle objects and other props | `props/SM_plant_pot_{01..03}`, `SM_shopping_cart_{01..02}`, `SM_trash_bag_{01..03}`, `SM_food_props_{01..05}`, `SM_electric_cabinet_01`, `SM_drain_pipe_{01..04}`, `SM_air_conditioner_{01..02}`. All are identified as available meshes only; no physics, breakage, push, sound or puzzle logic was verified. |
| Demo maps and example environments | `/Game/Urban_Street/maps/Overview_Map` and `/Game/Urban_Street/maps/Urban_Street_Demo`; three `Urban_Street_Demo_sharedassets/L{01..03}_LayerInfo` assets. Their layout and gameplay readiness were not inspected. |

**Potential applications, not implemented:** Balconies, air conditioners, fire escapes, drain pipes and stairs could form vertical routes; a plant pot could support the courtyard noise puzzle; tables, benches, carts and containers could support cover, hiding or route choice; traffic lights and barriers could help signal crossing puzzles. Tree meshes could anchor courtyard composition, subject to branch and collision checks. Demo maps may provide assembly examples, not ready-made Cat Ventures levels.

**Important gaps relative to the GDD:** No named vehicle, pigeon, dog, person, toy, movable box or dedicated neighbor prop appeared in this urban pack inventory. The animation pack has no named meow/vocalization, push, full climb/ledge-hang or explicit falling sequence. These are pack-level filename findings, not proof that the wider project lacks such assets. Object behavior, door operation, cat-scale collision, animation transitions and `ABP_Cat` usage all require later targeted verification before design commitment.

## Maps and settings

- Existing map: `/Game/ThirdPerson/Maps/ThirdPersonMap` (`Content/ThirdPerson/Maps/ThirdPersonMap.umap`).
- `Config/DefaultEngine.ini`: `EditorStartupMap=/Game/ThirdPerson/Maps/ThirdPersonMap.ThirdPersonMap`; `GameDefaultMap=/Game/CatVenture/Maps/BudapestCourtyard.BudapestCourtyard`; `GlobalDefaultGameMode=/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode.BP_ThirdPersonGameMode_C`.
- `Content/CatVenture/Maps/BudapestCourtyard.umap` was not present during the prior inspection. Launch behavior is untested. The current map configuration is temporary and intentional for experimentation; the final startup map, world structure, level transitions and streaming architecture are unresolved.
