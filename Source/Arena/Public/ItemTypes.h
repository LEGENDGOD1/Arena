// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemTypes.generated.h"

class UTexture2D;

UENUM(BlueprintType)
enum class EEquipmentSlot :uint8
{
	None, 
	Weapon, 
	Offhand, 
	Helmet, 
	Armour, 
	Boot
};
UENUM(BlueprintType)
enum class EWeaponType :uint8
{
	None, 
	Spear, 
	Bow
};

USTRUCT(BlueprintType)
struct FAbilitySlotData
{
	GENERATED_BODY()

UPROPERTY(EditAnywhere, BlueprintReadOnly)
FName AbilityID = NAME_None;

UPROPERTY(EditAnywhere, BlueprintReadOnly)
float CooldownDuration = 1.0f;

UPROPERTY(EditAnywhere, BlueprintReadOnly)
TObjectPtr<UTexture2D> Icon = nullptr;

UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
float Damage = 20.0f;

UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
float EnergyCost = 15.0f;

UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
float Range = 150.0f;

UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
float Radius = 60.0f;

};