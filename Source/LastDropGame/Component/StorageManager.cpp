// Fill out your copyright notice in the Description page of Project Settings.

#include "StorageManager.h"

#include "GlobalHeader/QyMacro.h"
#include "Interactable/Item/ItemObject.h"
#include "Net/UnrealNetwork.h"
#include "Struct/Inventory/QyStorage.h"

UStorageManager::UStorageManager()
{
	SetIsReplicatedByDefault(true);
	
	Storage = nullptr;
}

void UStorageManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(UStorageManager, Storage);
}

// Run on server
void UStorageManager::CreateStorage()
{
	Storage = GetWorld()->SpawnActor<AQyStorage>();
	Storage->SetOwner(GetOwner());
	Storage->Initialize(StorageSizeX, StorageSizeY, TileSize, EStorageType::ExternalStorage, TAG_Item_Type_None);

	for (const TSubclassOf<AItemObject> ItemObjectClass : InitialInventoryItem)
	{
		if (ItemObjectClass)
			TryAddItem(ItemObjectClass.GetDefaultObject());
	}
}

void UStorageManager::BeginPlay()
{
	Super::BeginPlay();
	
	CheckMissingVariable();

	if (GetOwner()->HasAuthority())
	{
		CreateStorage();
	}
}

void UStorageManager::TryAddItem(AItemObject* InItemObject) const
{
	AQyItem* ItemAdded;
	// Try add item into inventory
	Storage->TryAddItem(InItemObject, ItemAdded);
}

void UStorageManager::CheckMissingVariable() const
{
	if (!StorageSizeX || !StorageSizeY || !TileSize )
	{
		PRINT(Red, "UStorageManager: 1+ inventory spec is 0.")
	}
}
