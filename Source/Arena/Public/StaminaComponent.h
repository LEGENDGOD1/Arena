// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ARENA_API UStaminaComponent : public UActorComponent
{
	GENERATED_BODY()
public:
	// Sets default values for this component's properties
	UStaminaComponent();

	UFUNCTION(BlueprintCallable, Category = "Status")
	bool UseEnergy(float EnergyCost);

	UFUNCTION(BlueprintPure, Category = "Stats")
	bool HasEnoughEnergy(float EnergyCost) const;

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetEnergyPercent() const;

	// [ADDED] Read-only getters so Blueprints, UI, or other components can inspect exact stamina stats without modifying them.
	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetCurrentEnergy() const { return CurrentEnergy; }

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetMaxEnergy() const { return MaxEnergy; }

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetRegenRate() const { return RegenRate; }

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetRegenDelay() const { return RegenDelay; }

	// [ADDED] Safe runtime setters/modifiers so buffs, gear, or passives can change regen speed, max stamina, and post-spend delay during gameplay.
	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetRegenRate(float NewRegenRate);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ModifyRegenRate(float DeltaRegenRate);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetMaxEnergy(float NewMaxEnergy, bool bPreservePercent = true);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetRegenDelay(float NewRegenDelay);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void RestoreEnergy(float EnergyAmount);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void RegenEnergy(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Status")
	void GrantRegen(float RegenDuration);

	UFUNCTION(BlueprintCallable, Category = "Status")
	void ClearRegen();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	FTimerHandle IsRegeneratingEnergy;
	FTimerHandle RegenDelayTimerHandle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Status")
	bool bIsRegenerating = false;

	void StartRegen();

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float RegenRate = 15.0f;

	// [ADDED] Configurable pause (in seconds) before stamina starts regenerating after spending energy, replacing the hardcoded 1.0f value.
	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float RegenDelay = 1.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MaxEnergy = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	float CurrentEnergy = 100.0f;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};