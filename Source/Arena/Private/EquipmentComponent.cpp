#include "EquipmentComponent.h"
#include "ItemDataAsset.h"
#include "InventoryComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"

// 1. Constructor
UEquipmentComponent::UEquipmentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// 2. GetEquippedItem
UItemDataAsset* UEquipmentComponent::GetEquippedItem(EEquipmentSlot Slot) const
{
	const TObjectPtr<UItemDataAsset>* FoundItem = EquippedItems.Find(Slot);
	return FoundItem ? FoundItem->Get() : nullptr;
}

// 3. EquipItem
UItemDataAsset* UEquipmentComponent::EquipItem(UItemDataAsset* NewItem)
{
	if (!NewItem || NewItem->EquipmentSlot == EEquipmentSlot::None) //->this guards against uninitialized newitem or accessing a newitem from an equipmentslot that is set to having none
	{
		return nullptr;
	}

	const EEquipmentSlot Slot = NewItem->EquipmentSlot;
	UItemDataAsset* OldItem = GetEquippedItem(Slot);

	if (OldItem == NewItem)
	{
		return nullptr;
	}

	EquippedItems.Add(Slot, NewItem);
	UpdateSlotVisuals(Slot, NewItem);
	OnEquipmentChanged.Broadcast(Slot, NewItem, OldItem);

	return OldItem;
}

// 4. UnequipSlot
UItemDataAsset* UEquipmentComponent::UnequipSlot(EEquipmentSlot Slot)
{
	if (Slot == EEquipmentSlot::None)
	{
		return nullptr;
	}
	UItemDataAsset* OldItem = GetEquippedItem(Slot);
	if (!OldItem)
	{
		return nullptr;
	}
	
	EquippedItems.Remove(Slot);
	UpdateSlotVisuals(Slot, nullptr);
	OnEquipmentChanged.Broadcast(Slot, nullptr, OldItem);
	
	return OldItem;
}

// 6. UnequipToInventory
bool UEquipmentComponent::EquipFromInventory(UItemDataAsset* Item, UInventoryComponent* SourceInventory)
{
	if (!Item || !SourceInventory || !SourceInventory->HasItem(Item))
	{
		return false;
	}

	if (Item->EquipmentSlot == EEquipmentSlot::None)
	{
		return false;
	}

	if (!SourceInventory->RemoveItem(Item))
	{
		return false;
	}

	UItemDataAsset* OldItem = EquipItem(Item);
	
	if (OldItem) 
	{ 
		SourceInventory->AddItem(OldItem); }
	
	return true;
}

// 6. UnequipToInventory
bool UEquipmentComponent::UnequipToInventory(EEquipmentSlot Slot, UInventoryComponent* TargetInventory)
{
	if (!TargetInventory || Slot == EEquipmentSlot::None)
	{
		return false;
	}

	UItemDataAsset*  CurrentItem = GetEquippedItem(Slot);

	if (!CurrentItem)
	{
		return false;
	}

	if (!TargetInventory->AddItem(CurrentItem))
	{
		return false;
	}
	UnequipSlot(Slot);
	return true;
}

// 7. UpdateSlotVisuals
void UEquipmentComponent::UpdateSlotVisuals(EEquipmentSlot Slot, UItemDataAsset* NewItem)
{
	// Destroy any existing mesh in SpawnedItemMeshes for this Slot and Remove(Slot)
	if (TObjectPtr<UStaticMeshComponent>* ExistingMesh = SpawnedItemMeshes.Find(Slot))
	{
		if (*ExistingMesh)
		{
			(*ExistingMesh)->DestroyComponent();
		}
		SpawnedItemMeshes.Remove(Slot);
	}

	// If unequipping or item has no 3D mesh, stop here
	if (!NewItem || !NewItem->ItemMesh)
	{
		return;
	}

	// Cast GetOwner() to ACharacter*; verify OwnerCharacter and OwnerCharacter->GetMesh()
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	if (!OwnerCharacter || !OwnerCharacter->GetMesh())
	{
		return;
	}

	// Spawn, configure, attach to socket, and register the new mesh component
	UStaticMeshComponent* NewMeshComp = NewObject<UStaticMeshComponent>(OwnerCharacter);
	NewMeshComp->SetStaticMesh(NewItem->ItemMesh);
	NewMeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	NewMeshComp->SetupAttachment(OwnerCharacter->GetMesh(), NewItem->AttachSocketName);
	NewMeshComp->RegisterComponent();

	// Save the spawned mesh in our map so it can be cleaned up on future swaps
	SpawnedItemMeshes.Add(Slot, NewMeshComp);
}