#include "FmItemData.h"

#include "Interactable/Item/ItemEquipActor.h"
#include "Struct/Inventory/QyItem.h"
#include "Struct/Inventory/QyStorage.h"

FmItemData::FmItemData()
{
}

FmItemData::FmItemData(int InID, AQyStorage* InParentStorage,AItemObject* InItemObject,
	FIntPoint InLocation, FIntPoint InSize, int InQuantity, bool InIsRotated)
{
	ID = InID;
	
	ItemTransform = FItemTransform(InParentStorage, InLocation, InSize, InIsRotated);
	LastCommitItemTransform = ItemTransform;
	
	LastOperationStorage = InParentStorage;
	ItemObject = InItemObject;
	Quantity = InQuantity;
	IsBeingEquipped = false;
	bIsInQuickBar = false;
	bIsDeleted = false;
}