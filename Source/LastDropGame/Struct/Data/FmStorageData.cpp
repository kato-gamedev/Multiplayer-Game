#include "FmStorageData.h"

#include "Struct/Inventory/QyItem.h"
#include "Struct/Inventory/QyStorage.h"

FmStorageData::FmStorageData()
{
	ID = 0;
	bIsDeleted = false;
	StorageSizeX = 0;
	StorageSizeY = 0;
	TileSize = 0;
}

FmStorageData::FmStorageData(int InID, int InStorageSizeX, int InStorageSizeY, int InTileSize,
	EStorageType InStorageType, FGameplayTag InStorageItemType, AQyCharacter* OptionalOpener)
{
	ID = InID;
	bIsDeleted = false;
	StorageType = InStorageType;
	StorageItemType = InStorageItemType;
	StorageSizeX = InStorageSizeX;
	StorageSizeY = InStorageSizeY;
	TileSize = InTileSize;
	if (OptionalOpener)
	{
		Openers.Emplace(OptionalOpener);
	}
}