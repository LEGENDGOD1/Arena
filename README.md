

https://github.com/user-attachments/assets/a7ebbee5-a7da-48e0-b200-26fd4f5118e3

# Arena (Prototype 1)

This is a top-down combat prototype I built in Unreal Engine 5 using C++ and Blueprints.

The point of Prototype 1 was to get a basic combat loop working from start to finish without getting stuck on polish. You can walk around, swap weapons using Data Assets, cast 3 abilities with cooldowns and stamina costs, and damage a target with a working health bar. Animations and visuals are kept basic on purpose so I could focus on the code first and save bigger features for Prototype 2.

![Demo](docs/demo_proto1.gif)

## How the project is set up

Instead of putting all the logic in one big Character Blueprint, I split the gameplay into separate C++ Actor Components on `AArenaCharacter`. Blueprints are used for UI layout, animation graphs, and setting default values.

### C++ (`Source/Arena/`)

- `ItemTypes.h` and `ItemDataAsset`
  Holds the enums for equipment slots and weapon types, plus the struct for ability data (ID, cooldown, energy cost, damage, range, radius, icon). Weapons like `DA_Spear` and `DA_Bow` are Data Assets made from this, so they only hold static data.

- `InventoryComponent` and `EquipmentComponent`
  `InventoryComponent` is just the bag that holds item pointers. `EquipmentComponent` handles equipping items into slots, attaching the weapon mesh to the hand socket, and firing `OnEquipmentChanged` so other systems know when gear changes.

- `CombatComponent`
  Holds the combat state enum (`Idle`, `Recovering`, `Dashing`, `Attacking`, `Staggered`) and a timer for invulnerability frames. In Prototype 1, only `Idle` is actually active during gameplay. The other states are written in the component for later.

- `StaminaComponent`
  Tracks stamina, spends it when casting, pauses regen for a set delay (`RegenDelay`), and refills over time (`RegenRate`). Also has functions to change max stamina or regen speed while the game is running.

- `CooldownComponent`
  Tracks cooldowns for each `AbilityID` using world time timestamps instead of making a separate timer for every skill.

- `HealthComponent`
  Tracks HP, handles taking damage, checks if HP reached 0 (`IsDead`), and fires `OnHealthChanged` whenever HP updates.

- `WeaponCombatComponent`
  Connects the other components when you press an attack key. It checks if the character can act, if the ability is off cooldown, and if there is enough stamina. If everything passes, it runs a sphere sweep (`SweepMultiByChannel`) in front of the character and calls `UGameplayStatics::ApplyDamage`.

- `HealthBarWidget` and `AbilitySlotWidget`
  C++ parent classes for the UI widgets using `BindWidget`. `HealthBarWidget` listens to `OnHealthChanged` (and unbinds in `NativeDestruct`) and slowly lowers a trail bar behind the main health bar in `NativeTick`. `AbilitySlotWidget` updates the radial cooldown spin and countdown numbers.

### Blueprints and Editor

- `BP_TopDownCharacter`
  Sets the character mesh and default component stats. Right now it also holds the test key bindings and spawns the HUD on BeginPlay.

- `ABP_Unarmed`
  Handles single-speed walking (380) and blends upper-body weapon stances on `clavicle_r` based on the equipped weapon type.

- `WBP_AbilityBar`, `WBP_AbilitySlot`, `WBP_HealthBar`
  Handles how the widgets look on screen and the radial cooldown material (`M_CooldownSweep`).

## Problems I ran into and fixed

- Hitting the same target twice in one swing: `SweepMultiByChannel` was hitting both the target's capsule and mesh. Fixed it by saving hit actors in a `HitActors` array per swing and skipping duplicates.
- Losing stamina when an attack failed: Reordered `TryUseAbilitySlot` so state and cooldown checks happen before `UseEnergy()`.
- Wrong check order in `TakeDamage`: At first I checked `IsDead()` at the bottom and ran stagger before death, so dead targets could still trigger stagger on extra hits. Moved `IsDead()` to the top, checked invulnerability next, and returned early after `HandleDeath()`.
- Stamina regen not pausing after casting: `UseEnergy()` started the delay timer without turning `bIsRegenerating` off first, so stamina kept filling during the pause.
- Infinite loop on BeginPlay: Inside `WBP_AbilityBar`, the `InitializeStaminaBar` event was accidentally calling itself instead of setting the stamina component variable.

## What is missing (Prototype 2)

I stopped Prototype 1 here on purpose so it stays clean and finished. These are the things left to do in Prototype 2:

- Proper death handling: Right now `HandleDeath()` only stops movement and turns off capsule collision. There is no `Dead` state in `CombatComponent` yet, no ragdoll or death animation, and no respawn.
- Unused combat states: `Attacking`, `Dashing`, `Stagger` and `Recovering` exist in `CombatComponent` but are not hooked up to gameplay yet.
- Aiming toward the mouse: Attacks currently fire forward (`GetActorForwardVector()`), so you have to turn around to hit behind you. Next step is aiming toward the mouse cursor without breaking click-to-move.
- Cleaning up leftover Blueprint wiring: Moving input bindings into C++ (`SetupPlayerInputComponent`), moving HUD spawning into a `PlayerController` (so enemies do not spawn HUDs), giving `WBP_AbilityBar` a C++ parent class, and replacing `Event Tick` on the stamina bar with an event delegate.
- Separate enemy/dummy health setup: Keeping dummy regen or immortality separate instead of adding dummy flags into the player's `HealthComponent`.
- More combat mechanics: Multi-charge skills, cone hit checks, dashes, and weapon passives.

## Where I still struggle

I am still learning Unreal C++, so I want to be upfront about the parts I still find hard:

- Forgetting syntax I do not use often: I usually remember why a system exists and what it does, but if I do not touch things like delegate macros, timers, or `BindWidget` for a few days, I forget the exact syntax and have to look it up again.
- Reading system flow across multiple files: Once a project grows past a few files, I still struggle to trace how everything connects (like following data from a Data Asset to a component, through a delegate, and into a widget) without drawing it out first.
- Writing from a blank file: I can picture how a combat rule should work in the game, but turning it into C++ from scratch is still hard. Deciding between `public`, `protected`, and `private`, picking function parameters and return types, and keeping `.h` and `.cpp` synced up still takes a lot of trial and error.
- Unreal-specific boilerplate: Knowing when to use Unreal words vs regular C++ (`TObjectPtr` vs raw pointers, forward declarations vs `#include`, or Unreal's global `ApplyDamage` vs my own component functions) still trips me up.
- Small logic order bugs: Many of my bugs came from check order or C++ rules, like `&&` vs `||` grouping in `if` statements, checking `IsDead()` too late, or forgetting to flip a bool before starting a timer.

Right now I still lean on references when setting up new systems. For this prototype, I used Unreal docs, YouTube, and AI to help map out file structures, function names, and Unreal syntax I did not know yet, while I handled the gameplay rules, editor setup, testing, and debugging. Before starting Prototype 2, I plan to go through a structured UE5 C++ course and build smaller mechanics from scratch so writing and reading these connections becomes natural.

YOU CAN SEE THE DEMO VIDEO OF THE PROJECT:
