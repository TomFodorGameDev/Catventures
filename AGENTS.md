# Cat Ventures project instructions

- At the beginning of every new session, read `Documentation/ProjectMemory.md`, `Documentation/DevelopmentLog.md`, `Documentation/Backlog.md` and `Documentation/AssetInventory.md` before planning project changes.
- Consult `Documentation/GameDesign.md` and relevant technical documentation before implementing features. Treat verified Unreal implementation as the source of truth for current technical behavior.
- Inspect existing assets, Blueprints, settings and functionality before modifying or replacing them. Reuse existing systems wherever practical, preserve working functionality and user changes, and avoid unnecessary complexity.
- **Confirmed production constraint:** Design Cat Ventures around the existing imported cat animation library; there is no production capacity for new custom cat animations. Prioritize reuse. Use blending, montages, playback speed changes, IK and procedural adjustments where practical, and combine existing animations with Blueprint logic, physics and sound for interactions. Design traversal, environmental puzzles and character encounters around available motion. If a mechanic needs an unavailable animation, propose an alternative using existing assets. Do not create or commission new custom cat animations; avoid unnecessary animation-system complexity. See `Documentation/AssetInventory.md` for verified availability.
- After every investigation, implementation and bug fix, record useful findings in the project documentation. Update ProjectMemory and DevelopmentLog after implementation or bug fixes; adjust Backlog and AssetInventory when relevant. Update documentation when design decisions change. Avoid repeating investigations when reliable, current documentation exists.
- Record exact Blueprint names, `/Game/...` asset paths, dependencies and relevant settings. Distinguish confirmed requirements, implemented functionality, tested functionality, experimental settings, proposed features, known issues and unresolved decisions. Never claim functionality was tested unless testing occurred.
- Never treat experimental values as permanent requirements. Keep gameplay parameters configurable through exposed Blueprint variables, appropriate data assets or equivalent Unreal mechanisms where practical. Avoid unnecessary hardcoding of movement speed, jump height, grooming frequency, detection radius, chase duration, fall thresholds and similar tuning values.
- Prefer simple, maintainable solutions. Verify implementations through available compilation, Blueprint validation and gameplay testing; record which checks actually ran.
- Maintain `Documentation/Backlog.md` for proposed and unfinished work. A backlog entry is not approval. Do not implement unapproved features or make significant creative decisions independently.
- Keep documentation concise, accurate and free of unnecessary duplication; link to the relevant memory or design file. Verify the scope of edits before and after work, and do not overwrite or revert unrelated user changes.

## Non-Intrusive Development

The developer must be able to continue using the computer normally while Codex performs development tasks.

- Prioritize Unreal Engine MCP tools, terminal commands, scripts and direct project file operations.
- Do not take control of the physical mouse or keyboard.
- Do not move the mouse cursor or simulate desktop clicks.
- Do not bring Unreal Engine or other applications into the foreground unnecessarily.
- Do not switch active windows or interrupt the developer's current activity.
- Do not open additional visible windows unless necessary.
- Prefer non-interactive compilation, validation and testing methods wherever available.
- Do not launch visible Play in Editor sessions if they would interrupt the developer.
- Do not restart or close Unreal Engine without permission.
- Do not interfere with other applications or unrelated files.

If a task genuinely requires foreground interaction, desktop control or an action that would interrupt the developer:

1. Explain why it is necessary.
2. Explain whether a non-intrusive alternative exists.
3. Request permission before proceeding.
4. Continue with any remaining non-intrusive work where possible.

These rules apply permanently across all future Codex sessions unless explicitly overridden by the developer.
