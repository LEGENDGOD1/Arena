// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponCombatComponent.h"
#include "CombatComponent.h"
#include "EquipmentComponent.h"
#include "StaminaComponent.h"
#include "CooldownComponent.h"
#include "ItemDataAsset.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

// Sets default values for this component's properties
UWeaponCombatComponent::UWeaponCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

}


// Called when the game starts
void UWeaponCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	if (AActor* Owner = GetOwner())
	{
		CombatComp = Owner->FindComponentByClass<UCombatComponent>();
		EquipmentComp = Owner->FindComponentByClass<UEquipmentComponent>();
		StaminaComp = Owner->FindComponentByClass<UStaminaComponent>();
		CooldownComp = Owner->FindComponentByClass<UCooldownComponent>();
	}

	// ...
	
}

bool UWeaponCombatComponent::TryUseAbilitySlot(int32 SlotIndex)
{
	if (!CombatComp || !EquipmentComp || !StaminaComp || !CooldownComp)
	{
		return false;
	}

	if (!CombatComp->CanAct())
	{
		return false;
	}

	UItemDataAsset* EquippedWeapon = EquipmentComp->GetEquippedItem(EEquipmentSlot::Weapon);

	if (!EquippedWeapon || !EquippedWeapon->Abilities.IsValidIndex(SlotIndex))
	{
		return false;
	}

	const FAbilitySlotData& Ability = EquippedWeapon->Abilities[SlotIndex];
	
	if (CooldownComp->IsAbilityOnCooldown(Ability.AbilityID))
	{
		return false;
	}

	if (!StaminaComp->UseEnergy(Ability.EnergyCost))
	{
		return false;
	}

	CooldownComp->StartAbilityCooldown(Ability.AbilityID, Ability.CooldownDuration);

	PerformMeleeSweep(Ability.Range, Ability.Radius, Ability.Damage);

	return true;
}

int32 UWeaponCombatComponent::PerformMeleeSweep(float Range, float Radius, float Damage)
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (!Owner || !World)
	{
		return 0;
	}

	const FVector Start = Owner->GetActorLocation();
	const FVector End = Start + (Owner->GetActorForwardVector() * Range);

	TArray<FHitResult> HitResults;
	const FCollisionShape Sphere = FCollisionShape::MakeSphere(Radius);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Owner);

	World->SweepMultiByChannel(HitResults, Start, End, FQuat::Identity, ECC_Pawn, Sphere, QueryParams);

	DrawDebugSphere(World, End, Radius, 12, FColor::Green, false, 0.5f);

	TArray<AActor*> HitActors;
	for (const FHitResult& Hit : HitResults)
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor && !HitActors.Contains(HitActor))
		{
			HitActors.Add(HitActor);
			UGameplayStatics::ApplyDamage(HitActor, Damage, Owner->GetInstigatorController(), Owner, nullptr);
		}
	}

	return HitActors.Num();
}
