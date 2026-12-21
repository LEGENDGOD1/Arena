// Fill out your copyright notice in the Description page of Project Settings.

#include "InventoryComponent.h"
#include "ItemDataAsset.h"

// 1. Constructor
UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// 2. AddItem
bool UInventoryComponent::AddItem(UItemDataAsset* Item)
{
	if (!Item || Items.Num() >= MaxSlots)
	{
		return false;
	}

	Items.Add(Item);
	OnInventoryUpdated.Broadcast();
	return true;
}

// 3. RemoveItem
bool UInventoryComponent::RemoveItem(UItemDataAsset* Item)
{
	if (!Item)
	{
		return false;
	}
	const int32 RemovedIndex = Items.Find(Item);
	if (RemovedIndex != INDEX_NONE)
	{
		Items.RemoveAt(RemovedIndex);
		OnInventoryUpdated.Broadcast();
		return true;
	}
	return false;
}

// 4. HasItem
bool UInventoryComponent::HasItem(const UItemDataAsset* Item) const
{
	return Item && Items.Contains(Item);
}
