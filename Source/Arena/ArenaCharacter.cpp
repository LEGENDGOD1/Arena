// Copyright Epic Games, Inc. All Rights Reserved.

#include "ArenaCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/Material.h"
#include "Engine/World.h"
#include "HealthComponent.h"
#include "StaminaComponent.h"
#include "CombatComponent.h"
#include "CooldownComponent.h"
#include "TimerManager.h"
#include "WeaponCombatComponent.h"

AArenaCharacter::AArenaCharacter()
{
	// Set size for player capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 380.f;
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	// Create the camera boom component
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));

	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;

	// Create the camera component
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));

	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false;

	HealthComp = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComp"));
	StaminaComp = CreateDefaultSubobject<UStaminaComponent>(TEXT("StaminaComp"));
	CombatComp = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComp"));
	CooldownComp = CreateDefaultSubobject<UCooldownComponent>(TEXT("CooldownComp"));
	WeaponCombatComp = CreateDefaultSubobject<UWeaponCombatComponent>(TEXT("WeaponCombatComp"));

	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void AArenaCharacter::BeginPlay()
{
	Super::BeginPlay();

	// stub
}

void AArenaCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

	// stub
}

float AArenaCharacter::TakeDamage(
	float DamageAmount,
	FDamageEvent const& DamageEvent,
	AController* EventInstigator,
	AActor* DamageCauser)
{
	// 1. Front-door guard: ignore hits completely if this character is already dead
	if (HealthComp && HealthComp->IsDead())
	{
		return 0.0f;
	}

	// 2. Let Unreal's base AActor damage pipeline calculate the final damage number
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	// 3. I-frame guard: ignore the hit completely if invulnerable
	if (CombatComp && CombatComp->IsInvulnerable())
	{
		return 0.0f;
	}

	// 4. Subtract HP (no early return here unless this hit actually killed them)
	if (HealthComp && ActualDamage > 0.0f)
	{
		HealthComp->ApplyDamage(ActualDamage);

		// 5. Killing blow check: shut down the body and skip stagger
		if (HealthComp->IsDead())
		{
			HandleDeath();
			return ActualDamage;
		}
	}

	// 6. Still alive: apply (or refresh) Stagger, kill sliding momentum, and start/reset the recovery timer
	if (CombatComp && (CombatComp->TrySetState(ECombatState::Staggered) || CombatComp->IsStaggered()))
	{
		GetCharacterMovement()->StopMovementImmediately();
		GetWorldTimerManager().SetTimer(StaggerTimerHandle, this, &AArenaCharacter::EndStagger, StaggerDuration, false);
	}

	// 7. Report final damage back to whoever called ApplyDamage
	return ActualDamage;
}

void AArenaCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AArenaCharacter::EndStagger()
{
	if (HealthComp && HealthComp->IsDead())
	{
		return;
	}

	if (CombatComp)
	{
		CombatComp->TrySetState(ECombatState::Idle);
	}
}

void AArenaCharacter::HandleDeath()
{
	GetWorldTimerManager().ClearTimer(StaggerTimerHandle);
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}