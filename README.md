# Arena (Prototype 1)

Top-down combat prototype made in Unreal Engine 5 using C++ and Blueprints.

The goal for Prototype 1 was just to get the core loop working end to end: swap weapons using Data Assets, update the mesh and animation stance, cast abilities with cooldowns and stamina costs, and deal damage to a target with a working health bar. Visuals and animations are basic on purpose so I could wrap up the systems first and save heavier features for Prototype 2.

![Demo](docs/demo_proto1.gif)

## Project structure

Most gameplay logic is split across separate `UActorComponent` classes on `AArenaCharacter` instead of putting everything into one character class or Blueprint. Blueprints handle widget layouts, anim graphs, and picking asset defaults.

### C++ (`Source/Arena/`)
- `ItemTypes.h` and `ItemDataAsset`: Holds `EEquipmentSlot`, `EWeaponType`, and `FAbilitySlotData` (ability ID, cooldown, energy cost, damage, range, radius, icon). Weapons like `DA_Spear` and `DA_Bow` are data assets with no runtime state.
- `InventoryComponent` and `EquipmentComponent`: Inventory just stores item pointers. Equipment handles swapping items into slots, attaching the static mesh to the socket, and broadcasting `OnEquipmentChanged`.
- `CombatComponent`: Tracks combat states (`Idle`, `Recovering`, `Dashing`, `Attacking`, `Staggered`) and timed invulnerability frames using `FTimerHandle`.
- `StaminaComponent`: Handles energy costs, delayed regen (`RegenDelay`, `RegenRate`, `MaxEnergy`), and runtime setters/modifiers for future gear or buffs.
- `CooldownComponent`: Tracks ability cooldowns per `AbilityID` using world-clock timestamps instead of running separate timers for every slot.
- `HealthComponent`: Handles incoming damage, death checks, and broadcasts `OnHealthChanged`.
- `WeaponCombatComponent`: Caches the sibling components in `BeginPlay()`, checks state, cooldown, and stamina, runs `SweepMultiByChannel` for melee hits, and calls `UGameplayStatics::ApplyDamage`.
- `HealthBarWidget` and `AbilitySlotWidget`: C++ base classes for the UMG widgets using `BindWidget`. `HealthBarWidget` binds to `OnHealthChanged` (unbinds in `NativeDestruct`) and interpolates a delayed damage trail bar in `NativeTick`. `AbilitySlotWidget` drives the radial cooldown material and countdown text.

### Blueprints / Editor
- `BP_TopDownCharacter`: Sets the mesh, component defaults, and currently holds the prototype input bindings and HUD setup.
- `ABP_Unarmed`: Single walk speed (380) locomotion with upper-body weapon stances blended on `clavicle_r` using `Layered blend per bone` and `Blend Poses (EWeaponType)`.
- `WBP_AbilityBar`, `WBP_AbilitySlot`, `WBP_HealthBar`: Widget layout, styling, and the radial cooldown material (`M_CooldownSweep`).

## Bugs and issues I ran into

- Double hits on one swing: `SweepMultiByChannel` was hitting both the target's capsule and skeletal mesh. Added a `HitActors` array per sweep to skip any actor already hit during that swing.
- Stamina draining on failed casts: Reordered `TryUseAbilitySlot` so `CanAct()`, weapon/slot checks, and cooldown checks all run before `UseEnergy()`.
- `TakeDamage` check order: Earlier I had the dead check at the bottom and stagger running before death, so dead targets could still trigger stagger logic on follow-up hits. Moved `IsDead()` to the top, checked i-frames before taking HP, and returned early on lethal hits after `HandleDeath()`.
- Stamina regen not pausing: `UseEnergy()` started the delay timer without setting `bIsRegenerating = false` first, so regen kept ticking through the delay.

## What is still rough (Prototype 2)

Some things were left in Blueprints or kept simple so I could finish Prototype 1 without dragging it out:

- Move the leftover Blueprint glue to C++: input bindings into `SetupPlayerInputComponent`, HUD spawning into `PlayerController` (so enemy characters do not spawn HUDs), a C++ `AbilityBarWidget` parent class, and an `OnStaminaChanged` delegate to replace `Event Tick` polling in `WBP_AbilityBar`.
- Cursor-aimed attacks: Right now sweeps fire along `GetActorForwardVector()`, so you have to turn around to hit behind you. In Prototype 2 I will project the mouse cursor onto the character's ground plane and aim attacks toward it without breaking click-to-move.
- Multi-charge abilities, cone hit filtering, dashes, and weapon passives.
- Separate mob/dummy health setup instead of adding dummy regen or immortality toggles to the player's `HealthComponent`.
