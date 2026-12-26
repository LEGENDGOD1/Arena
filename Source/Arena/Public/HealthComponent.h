// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

UENUM(BlueprintType)
enum class EHealthStatusEffects : uint8
{
	None,
	ReductionDebuff,
	RegenDebuff,
	HealingSickness,
	HealingDebuff
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHealthChanged, float, CurrentHealth, float, MaxHealth, float, DamageDealt);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ARENA_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UHealthComponent();

	UPROPERTY(BlueprintAssignable, Category = "Stats")
	FOnHealthChanged OnHealthChanged;

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetCurrentHealth() const
	{
		return CurrentHealth;
	}

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetMaxHealth() const
	{
		return MaxHealth;
	}

	UFUNCTION(BlueprintPure, Category = "Stats")
	bool IsDead() const;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	bool ApplyDamage(float Dmg);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	bool RegenHealth(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void GrantHpRegen(float RegenDuration);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ClearHealthRegen();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	EHealthStatusEffects CurrentStatusEffect = EHealthStatusEffects::None;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetupHealth(float NewMaxHealth, float NewRegenRate);

	UFUNCTION(BlueprintPure, Category = "Stats")
	bool IsRegenerating() const
	{
		return bHpRegenerating;
	}

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	float CurrentHealth = 100.0f;

	FTimerHandle HpIsregen;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	bool bHpRegenerating = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	float RegenRate = 15.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	float MaxHealth = 100.0f;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};