# Arena — Prototype 1 (UE5 C++ Top-Down Combat Systems)

A modular, data-driven top-down combat prototype built in **Unreal Engine 5 (C++ & Blueprints)**. Prototype 1 focuses on establishing a decoupled gameplay architecture where swappable weapon Data Assets drive meshes, animation stances, ability stats, cooldowns, resource costs, and HUD feedback end-to-end.

<!-- Replace with your 24s demo clip or GIF (e.g., uploaded to GitHub issue/release or repo assets) -->
![Arena Prototype 1 Demo](docs/demo_proto1.gif)

---

## Architecture Overview

Gameplay rules, state transitions, timers, and hit detection live in modular C++ `UActorComponent` classes mounted on `AArenaCharacter`. Blueprints, UMG, and Data Assets are used strictly for visual presentation, animation state machines, and tunable content—keeping worker components isolated from UI and from each other.

### Core C++ Systems (`Source/Arena/`)
- **Data Layer (`ItemTypes.h`, `UItemDataAsset`)**: Defines shared enums (`EEquipmentSlot`, `EWeaponType`), `FAbilitySlotData` (ID, cooldown, energy cost, damage, range, radius, icon), and static item cards (`DA_Spear`, `DA_Bow`) with zero runtime state.
- **Inventory & Equipment (`UInventoryComponent`, `UEquipmentComponent`)**: Decouples bag storage from equipped gear slots. Handles swapping, skeletal socket mesh attachment, and broadcasts `OnEquipmentChanged` so animations and UI react without tight coupling.
- **Combat State & Resources (`UCombatComponent`, `UStaminaComponent`, `UCooldownComponent`, `UHealthComponent`)**:
  - `UCombatComponent`: Mutual-exclusion combat state machine (`Idle`, `Recovering`, `Dashing`, `Attacking`, `Staggered`) with `FTimerHandle`-driven invulnerability frames.
  - `UStaminaComponent`: Energy spending, delayed regeneration (`RegenDelay`), and safe runtime stat modifiers (`SetRegenRate`, `ModifyRegenRate`, `SetMaxEnergy`) with percentage preservation.
  - `UCooldownComponent`: Timestamp-based per-ability cooldown tracking (`AbilityID`) with spam-guarded activation and remaining-time queries.
  - `UHealthComponent`: Damage handling, death state, and `OnHealthChanged` multicast delegate broadcasting.
- **Attack Coordinator (`UWeaponCombatComponent`)**: Caches sibling components once in `BeginPlay()`, enforces strict cast gating (`CanAct` → weapon/slot validity → cooldown → stamina), runs `SweepMultiByChannel` melee hit detection with debug sphere visualization, and routes hits through `UGameplayStatics::ApplyDamage`.
- **C++-Backed UI (`UHealthBarWidget`, `UAbilitySlotWidget`)**: Uses `meta = (BindWidget)` / `BindWidgetOptional`. `UHealthBarWidget` binds dynamically to `OnHealthChanged` (unbinding in `NativeDestruct`) and interpolates a delayed damage trail (`FMath::FInterpTo`) in `NativeTick`. `UAbilitySlotWidget` drives a `UMaterialInstanceDynamic` radial cooldown sweep and countdown timer.

### Blueprint / Editor Layer
- **`BP_TopDownCharacter`**: Thin Blueprint subclass configuring character mesh, component stat defaults, and Prototype 1 input/HUD glue.
- **`ABP_Unarmed`**: Weapon-aware animation blueprint using `Blend Poses (EWeaponType)`, `Layered blend per bone` (`clavicle_r` with Mesh Space Rotation Blend) for upper-body spear stances over grounded single-speed locomotion.
- **`WBP_AbilityBar`, `WBP_AbilitySlot`, `WBP_HealthBar`**: UMG layout, styling, and `M_CooldownSweep` radial material.

---

## Engineering Problems Solved & Design Decisions

- **Preventing Multi-Collider Double Hits**: Unreal characters expose both a Capsule and Skeletal Mesh to physics sweeps. `PerformMeleeSweep` deduplicates `FHitResult` actors per swing (`HitActors` array) before calling `ApplyDamage`, ensuring one attack never hits the same target twice.
- **Strict Cast Gating Order**: `TryUseAbilitySlot` validates combat state, weapon slot validity, and active cooldowns *before* calling `StaminaComp->UseEnergy()`, guaranteeing rejected inputs never drain stamina.
- **Damage Pipeline Ordering (`AArenaCharacter::TakeDamage`)**: Ordered guards strictly as `IsDead()` → `Super::TakeDamage()` → `IsInvulnerable()` → `ApplyDamage()` → lethal `HandleDeath()` (bypassing stagger) → non-lethal `Staggered` + `StopMovementImmediately()` + recovery timer.
- **Controlled Single-Speed Locomotion**: Locked base movement speed (`380.f`) and locomotion gait in `ABP_Unarmed` so baseline positioning stays deliberate and burst mobility is reserved strictly for abilities.
- **Intentional Scope Discipline**: Kept Prototype 1 single-player and stripped out experimental shaders/systems not yet backed by full understanding to ship a clean, verifiable vertical slice before expanding.

---

## Known Technical Debt & Prototype 2 Scope

Prototype 1 intentionally leaves a small amount of Blueprint glue in `BP_TopDownCharacter` and `WBP_AbilityBar` to keep iteration fast. Planned upgrades for **Prototype 2**:

1. **Migrate Remaining Glue to C++**: Move input bindings into `SetupPlayerInputComponent` (Enhanced Input), move HUD spawning to `AArenaPlayerController`, create a C++ `UAbilityBarWidget` base class, and replace `WBP_AbilityBar`'s `Event Tick` stamina polling with an `OnStaminaChanged` delegate.
2. **Directional Cursor Aiming**: Project cursor position onto the character's ground plane (`DeprojectMousePositionToWorld` + `RayPlaneIntersection`) to rotate and aim abilities independently of click-to-move pathing.
3. **Expanded Combat Mechanics**: Multi-charge ability ammo, cone-angle hit filtering, dash/mobility abilities, and weapon passives.
4. **Separate Mob / Dummy Health Architecture**: Split player and enemy/dummy health behaviors cleanly rather than adding test flags to the shared player `UHealthComponent`.

---

## Tech Stack
- **Engine**: Unreal Engine 5
- **Languages**: C++ (Core Systems & UI Logic), Blueprints / UMG / AnimBP (Presentation & Layout)
