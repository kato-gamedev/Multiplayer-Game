#pragma once

#include "GlobalHeader/QyGameplayTag.h"
#include "Struct/Data/FmItemData.h"
#include "Struct/Inventory/FmInventoryTile.h"

#include "FmStorageData.generated.h"

class AQyCharacter;
class AQyStorage;
class AQyItem;

USTRUCT(BlueprintType)
struct FmStorageData
{
	GENERATED_BODY()
	
	FmStorageData();
	FmStorageData(int InID, int InStorageSizeX, int InStorageSizeY, int InTileSize,
		EStorageType InStorageType, FGameplayTag InStorageItemType, AQyCharacter* OptionalOpener = nullptr);

	// VARIABLE
	
	// Identify
	UPROPERTY(BlueprintReadOnly)
	int ID;
	UPROPERTY(BlueprintReadOnly)
	bool bIsDeleted;
	
	//- Property
	UPROPERTY(BlueprintReadOnly)
	EStorageType StorageType = EStorageType::NoType;
	UPROPERTY()
	FGameplayTag StorageItemType = TAG_Item_Type_None;
	UPROPERTY(BlueprintReadOnly)
	int StorageSizeX;
	UPROPERTY(BlueprintReadOnly)
	int StorageSizeY;
	UPROPERTY(BlueprintReadOnly)
	int TileSize;

	//- Array
	UPROPERTY(BlueprintReadOnly)
	TArray<AQyCharacter*> Openers;
	UPROPERTY(BlueprintReadOnly)
	TArray<FmInventoryTile> Tiles;
	UPROPERTY(BlueprintReadOnly)
	TArray<AQyItem*> Items;

	// OPERATOR
	bool operator==(const FmStorageData&) const = default;
};
