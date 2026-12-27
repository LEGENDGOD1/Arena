#include "StaminaComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

UStaminaComponent::UStaminaComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UStaminaComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentEnergy = MaxEnergy;
	bIsRegenerating = true;
}

void UStaminaComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bIsRegenerating && CurrentEnergy < MaxEnergy)
	{
		RegenEnergy(DeltaTime);
	}
}

bool UStaminaComponent::UseEnergy(float EnergyCost)
{
	if (EnergyCost < 0.0f || CurrentEnergy < EnergyCost)
	{
		return false;
	}

	CurrentEnergy = FMath::Clamp(CurrentEnergy - EnergyCost, 0.0f, MaxEnergy);
	bIsRegenerating = false;

	// [UPDATED] Replaced the hardcoded 1.0f delay with RegenDelay (and resume immediately if RegenDelay is set to 0 or less).
	if (RegenDelay <= 0.0f)
	{
		bIsRegenerating = true;
	}
	else if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RegenDelayTimerHandle);
		World->GetTimerManager().SetTimer(
			RegenDelayTimerHandle,
			this,
			&UStaminaComponent::StartRegen,
			RegenDelay,
			false
		);
	}

	return true;
}

void UStaminaComponent::StartRegen()
{
	bIsRegenerating = true;
}

bool UStaminaComponent::HasEnoughEnergy(float EnergyCost) const
{
	return CurrentEnergy >= EnergyCost;
}

float UStaminaComponent::GetEnergyPercent() const
{
	if (MaxEnergy <= 0.0f)
	{
		return 0.0f;
	}

	return CurrentEnergy / MaxEnergy;
}

// [ADDED] Overwrites RegenRate directly while clamping at 0.0f so regeneration never becomes negative.
void UStaminaComponent::SetRegenRate(float NewRegenRate)
{
	RegenRate = FMath::Max(0.0f, NewRegenRate);
}

// [ADDED] Adds or subtracts from RegenRate so overlapping buffs or debuffs stack cleanly without overwriting each other.
void UStaminaComponent::ModifyRegenRate(float DeltaRegenRate)
{
	RegenRate = FMath::Max(0.0f, RegenRate + DeltaRegenRate);
}

// [ADDED] Updates MaxEnergy (ignoring invalid <= 0 values) and scales CurrentEnergy to keep the same bar percentage when equipping/unequipping gear.
void UStaminaComponent::SetMaxEnergy(float NewMaxEnergy, bool bPreservePercent)
{
	if (NewMaxEnergy <= 0.0f)
	{
		return;
	}

	const float OldPercent = GetEnergyPercent();
	MaxEnergy = NewMaxEnergy;

	if (bPreservePercent)
	{
		CurrentEnergy = FMath::Clamp(MaxEnergy * OldPercent, 0.0f, MaxEnergy);
	}
	else
	{
		CurrentEnergy = FMath::Clamp(CurrentEnergy, 0.0f, MaxEnergy);
	}
}

// [ADDED] Updates the post-spend regeneration pause duration at runtime (clamped at 0.0f).
void UStaminaComponent::SetRegenDelay(float NewRegenDelay)
{
	RegenDelay = FMath::Max(0.0f, NewRegenDelay);
}

void UStaminaComponent::RestoreEnergy(float EnergyAmount)
{
	if (EnergyAmount <= 0.0f)
	{
		return;
	}

	CurrentEnergy = FMath::Clamp(CurrentEnergy + EnergyAmount, 0.0f, MaxEnergy);
}

void UStaminaComponent::RegenEnergy(float DeltaTime)
{
	if (DeltaTime <= 0.0f || CurrentEnergy >= MaxEnergy)
	{
		return;
	}

	CurrentEnergy = FMath::Clamp(CurrentEnergy + (RegenRate * DeltaTime), 0.0f, MaxEnergy);
}

void UStaminaComponent::GrantRegen(float RegenDuration)
{
	if (RegenDuration <= 0.0f)
	{
		return;
	}
	if (CurrentEnergy < MaxEnergy)
	{
		bIsRegenerating = true;
	}

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			IsRegeneratingEnergy,
			this,
			&UStaminaComponent::ClearRegen,
			RegenDuration,
			false
		);
	}
}

void UStaminaComponent::ClearRegen()
{
	bIsRegenerating = false;

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(IsRegeneratingEnergy);
	}
}