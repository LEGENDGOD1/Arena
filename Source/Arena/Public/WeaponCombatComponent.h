// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponCombatComponent.generated.h"

class UCombatComponent;
class UEquipmentComponent;
class UCooldownComponent;
class UStaminaComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ARENA_API UWeaponCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UWeaponCombatComponent();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool TryUseAbilitySlot(int32 SlotIndex);
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	
	UPROPERTY()
	TObjectPtr<UCombatComponent> CombatComp;
	UPROPERTY()
	TObjectPtr<UEquipmentComponent> EquipmentComp;
	UPROPERTY()
	TObjectPtr<UStaminaComponent> StaminaComp;
	UPROPERTY()
	TObjectPtr<UCooldownComponent> CooldownComp;

	int32 PerformMeleeSweep(float Range, float Radius, float Damage);
};
