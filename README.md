# GAS Input System

Lyra-style Enhanced Input to Gameplay Ability System plugin for Unreal Engine 5.5 or later.

## Files

| File | Purpose |
|------|---------|
| GISGameplayTags | Example tags (customize for your game) |
| GISGameplayAbility | Base ability with activation policy |
| GISAbilitySystemComponent | Custom ASC with ProcessAbilityInput |
| GISInputConfig | Data Asset: InputAction → Tag |
| GISAbilitySet | Data Asset: Tag → Ability |
| GISInputComponent | Input binding helpers |
| GISAssetManager | Initializes tags on startup |
| GISPlayerController | Calls ProcessAbilityInput |

## Setup

1. Copy plugin to `Plugins/` folder
2. Project Settings:
   - Asset Manager Class → `GISAssetManager`
   - Default Input Component → `GISInputComponent`
   - Player Controller → `GISPlayerController`
3. Create Data Assets:
   - `GISInputConfig`: Map InputActions to InputTags
   - `GISAbilitySet`: Map InputTags to Abilities
4. In Character:
   - Bind native actions (Move, Look)
   - Bind ability actions
   - Call ASC->AbilityInputTagPressed/Released

## Activation Policies

| Policy | Behavior |
|--------|----------|
| OnInputTriggered | Activate on press |
| WhileInputActive | Activate while held |
| OnSpawn | Activate when granted |
| Manual | Code only |

## Combo Inputs / Waiting for Other Inputs

Every ability input fires a **Gameplay Event** that active abilities can listen for with the `Wait Gameplay Event` node:

| Input | Event tag |
|-------|-----------|
| Pressed | `InputTag.X` |
| Released | `InputTag.Released.X` |

If you add your own input tag, also register its `InputTag.Released.X` tag. Without it, no release event is sent.

### Multiplayer

On a client, each event runs locally and is also sent to the server with a prediction key, so predicted abilities receive it on both sides. The server only accepts tags under `InputTag`. The Ability System Component must be replicated and owned by the player.

Use these events inside abilities that are already active. To activate an ability from input, set its tag in the `GISAbilitySet` rather than adding an ability trigger for `InputTag.X`, or it may activate twice on the server.

### Example 1: Charged Shot + Ammo Switch
```
GA_ChargedShot (activated by holding LMB):
  → Play Charge Animation
  → Wait Gameplay Event: InputTag.Interact
      → On Event: Switch Ammo Type
  → Wait Input Release
      → Fire Shot
```

### Example 2: Dash Attack Combo
```
GA_Dash (activated by pressing Space):
  → Start Dash Movement
  → Wait Gameplay Event: InputTag.PrimaryAction
      → On Event: Perform Dash Attack
  → Wait for Dash End
      → End Ability
```

### Example 3: Block + Parry Counter
```
GA_Block (activated by holding RMB):
  → Enter Block State
  → Wait Gameplay Event: InputTag.Ability1
      → On Event: Execute Parry Counter
  → Wait Input Release
      → Exit Block State
```

### How It Works
1. Player holds LMB → GA_ChargedShot activates
2. GA_ChargedShot starts "Wait Gameplay Event: InputTag.Interact"
3. Player presses F → fires InputTag.Interact event
4. GA_ChargedShot receives event → switches ammo

## License

MIT
