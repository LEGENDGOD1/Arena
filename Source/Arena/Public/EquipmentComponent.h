// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemTypes.h"
#include "EquipmentComponent.generated.h"

class UItemDataAsset;
class UInventoryComponent;
class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEquipmentChanged, EEquipmentSlot, Slot, UItemDataAsset*, NewItem, UItemDataAsset*, OldItem);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ARENA_API UEquipmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UEquipmentComponent();

	UPROPERTY(BlueprintAssignable, Category = "Equipment")
	FOnEquipmentChanged OnEquipmentChanged;

	UFUNCTION(BlueprintCallable, Category = "Equipment")
	UItemDataAsset* EquipItem(UItemDataAsset* NewItem);

	UFUNCTION(BlueprintCallable, Category = "Equipment")
	UItemDataAsset* UnequipSlot(EEquipmentSlot Slot);

	UFUNCTION(BlueprintCallable, Category = "Equipment")
	bool EquipFromInventory(UItemDataAsset* Item, UInventoryComponent* SourceInventory);

	UFUNCTION(BlueprintCallable, Category = "Equipment")
	bool UnequipToInventory(EEquipmentSlot Slot, UInventoryComponent* TargetInventory);

	UFUNCTION(BlueprintPure, Category = "Equipment")
	UItemDataAsset* GetEquippedItem(EEquipmentSlot Slot) const;

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Equipment")
	TMap<EEquipmentSlot, TObjectPtr<UItemDataAsset>> EquippedItems;

private: 
	UPROPERTY()
	TMap<EEquipmentSlot, TObjectPtr<UStaticMeshComponent>> SpawnedItemMeshes;

	void UpdateSlotVisuals(EEquipmentSlot Slot, UItemDataAsset* NewItem);
};
