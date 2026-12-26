// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBarWidget.generated.h"

class UProgressBar;
class UTextBlock;
class UHealthComponent;
class UMaterialInstanceDynamic;

UCLASS()
class ARENA_API UHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "UI")
	void InitializeHealthBar(UHealthComponent* InHealthComp);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateHealthDisplay(float CurrentHealth, float MaxHealth, float DamageDealt = 0.0f);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	// Optional ghost bar layered BEHIND HealthBar in UMG
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> DamageTrailBar;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> HealthText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> DamageText;

	// Brief flash before the lost chunk begins breaking into shards
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI|Trail")
	float TrailDelayDuration = 0.08f;

	// How long it takes the lost chunk to completely vaporize
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI|Trail")
	float VaporizeDuration = 0.45f;

	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual void NativeDestruct() override;

private:
	UPROPERTY()
	TObjectPtr<UHealthComponent> TrackedHealthComp;

	FTimerHandle HideDamageTimerHandle;

	float TargetHealthPercent = 1.0f;
	float TrailHealthPercent = 1.0f;
	float TrailDelayRemaining = 0.0f;

	UFUNCTION()
	void HandleHealthChanged(float CurrentHealth, float MaxHealth, float DamageDealt);

	void HideDamageText();
};