# Immersive sim starter framework

An Unreal Engine C++ starting point for first-person stealth and immersive sim games.
It gives you a playable base (guard AI, light and noise stealth, combat, interaction and HUD),
split into components and subsystems that you can tune in the editor and build on.

**[▶ Gameplay video](https://www.youtube.com/watch?v=u4K45k2TtQs)**

## Highlights

- **Guards that actually search.** A custom EQS test sends them ahead of the target's last movement direction,
  skipping checked spots and spots walled off from the last known position.
- **Readable, tunable detection.** Sight and hearing fill a detection meter, shaped by curves for distance,
  angle and loudness, with separate thresholds for starting and ending a chase.
- **One combat component for player and AI.** A weapon and its attack are described by a Data Asset.
- **Noise as a shared system.** Any code or Blueprint can emit a noise that guards react to.
- **HUD that works out of the box** and can be restyled with a Data Asset or Widget Blueprints.

## Systems

### Guard AI
- AI Perception (sight and hearing), Behavior Tree tasks and Blackboard.
- States with priorities: `Patrol`, `Investigate`, `Alerted`, `Suspicious`, `Chase`.
- `DetectionComponent`: detection meter, hearing value with decay, state transitions.
- `InvestigationComponent`: last known position, movement direction, visited search points.
- `AlertComponent` + `AlertSubsystem`: a guard starting a chase calls the others.
- Patrol points are set per guard in the level.

### Stealth
- Custom AI sight check: crouching in shadow hides the player.
- Footsteps, landings and thrown object impacts produce noise; crouched steps are silent.
- Throwable objects work as distractions.

### Combat
- `CombatComponent` is used by both the player and guards: equips a weapon to a skeleton socket,
  plays the attack montage and prevents attacks from overlapping.
- `CombatData` (Data Asset): weapon class, socket name, attack montage. A new weapon setup needs no new C++.
- Damage goes through the `IAttributable` interface, so the attacker does not need to know the target's class.

### Health
- `AttributeComponent`: health, optional regeneration, change and depletion events.

### Interaction
- `InteractorComponent` on the player traces from the camera.
- `InteractableComponent` makes an actor interactive and reports who used it.
- Included examples: physics items you can pick up and throw, keys, locked doors with curve-driven animation.

### Player
- First-person character with Enhanced Input: move, look, jump, crouch, interact, throw, attack.

### HUD
- Health bar, awareness state text and directional detection indicators, built in C++ with UMG.
- `HUDStyleData`: state labels, colors, priorities, display range and indicator size.


| Action | Key |
|---|---|
| Move | WASD |
| Jump | Space |
| Interact| E |
| Throw | T |
| Crouch| C |
| Attack | LMB |
