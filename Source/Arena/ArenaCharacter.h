// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ArenaCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UHealthComponent;
class UStaminaComponent;
class UCombatComponent;
class UCooldownComponent;
class UWeaponCombatComponent;

/**
 *  A controllable top-down perspective character
 */
UCLASS(abstract)
class AArenaCharacter : public ACharacter
{
	GENERATED_BODY()

private:

	/** Top down camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> TopDownCameraComponent;

	/** Camera boom positioning the camera above the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;


public:

	/** Constructor */
	AArenaCharacter();

	/** Initialization */
	virtual void BeginPlay() override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	/** Update */
	virtual void Tick(float DeltaSeconds) override;


	virtual float TakeDamage(
		float DamageAmount,
		struct FDamageEvent const& DamageEvent,
		class AController* EventInstigator,
		AActor* DamageCauser
	) override;

	/** Returns the camera component **/
	UCameraComponent* GetTopDownCameraComponent() const { return TopDownCameraComponent.Get(); }

	/** Returns the Camera Boom component **/
	USpringArmComponent* GetCameraBoom() const { return CameraBoom.Get(); }

	UHealthComponent* GetHealthComponent() const { return HealthComp.Get(); }
	UStaminaComponent* GetStaminaComponent() const { return StaminaComp.Get(); }
	UCombatComponent* GetCombatComponent() const { return CombatComp.Get(); }
	UCooldownComponent* GetCooldownComponent() const { return CooldownComp.Get(); }
	UWeaponCombatComponent* GetWeaponCombatComponent() const { return WeaponCombatComp.Get(); }

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UHealthComponent> HealthComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaminaComponent> StaminaComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCombatComponent> CombatComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCooldownComponent> CooldownComp;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	float StaggerDuration = 0.4f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UWeaponCombatComponent> WeaponCombatComp;


	FTimerHandle StaggerTimerHandle;

	void EndStagger();
	void HandleDeath();
};
