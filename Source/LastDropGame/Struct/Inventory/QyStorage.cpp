

// MUST INCLUDE
#include "Struct/Inventory/QyStorage.h"

// MY INCLUDE
#include "Character/QyCharacter.h"
#include "Player/QyPlayerController.h"
#include "Component/InventoryManager.h"
#include "Interactable/Item/ItemObject.h"
#include "GlobalHeader/QyMacro.h"

#include "Widget/MainWidget.h"
#include "Interactable/Item/ItemEquipActor.h"
#include "Net/UnrealNetwork.h"
#include "Struct/Data/FmStorageData.h"
#include "Struct/Inventory/FmInventoryTile.h"
#include "Struct/Inventory/QyItem.h"


AQyStorage::AQyStorage()
{
	bReplicates = true;
	bNetUseOwnerRelevancy = true;

	Data = FmStorageData();
	HasDisplayingWidget = false;
}

void AQyStorage::Initialize(int InStorageSizeX, int InStorageSizeY, int InTileSize, EStorageType InStorageType,
	FGameplayTag InStorageItemType, AQyCharacter* OptionalOpener)
{
	Data = FmStorageData(GetUniqueID(), InStorageSizeX, InStorageSizeY, InTileSize, InStorageType,
		InStorageItemType, OptionalOpener);
	for (int i = 0; i < InStorageSizeX * InStorageSizeY; i++)
	{
		Data.Tiles.Emplace(FmInventoryTile(i));
	}
}

void AQyStorage::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AQyStorage, Data);
}

void AQyStorage::BeginPlay()
{
	Super::BeginPlay();
}

void AQyStorage::OnRep_Data()
{
	if (AQyPlayerController* QyPlayerController = Cast<AQyPlayerController>(GetWorld()->GetFirstPlayerController()))
		if (AQyCharacter* QyCharacter = QyPlayerController->GetQyCharacter()) if (QyCharacter->CanDisplayWidget())
	{
		if (Data.Openers.Contains(QyCharacter))
		{
			// Fix
			// QyCharacter->GetInventoryManager()->OnRefreshStorageDelegate.Broadcast(this);
		}
		return;
	}
	// Wait for PlayerCharacter, PlayerController, MainWidget
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &AQyStorage::Timer_TryCreateStorageWidget, 0.1f, true);
}

void AQyStorage::Timer_TryCreateStorageWidget()
{
	if (AQyPlayerController* QyPlayerController = Cast<AQyPlayerController>(GetWorld()->GetFirstPlayerController()))
		if (AQyCharacter* QyCharacter = QyPlayerController->GetQyCharacter()) if (QyCharacter->CanDisplayWidget())
	{
		if (Data.Openers.Contains(QyCharacter))
		{
			// Fixa
			// QyCharacter->GetInventoryManager()->OnRefreshStorageDelegate.Broadcast(this);
		}
		GetWorldTimerManager().ClearAllTimersForObject(this);
	}
}


// MAIN FUNCTION

bool AQyStorage::TryAddItem(AItemObject* InItemObject, AQyItem*& OutItem)
{
	if (!GetWorld())
	{
		return false;
	}
	// Item to add
	AQyItem* ItemToAdd = GetWorld()->SpawnActor<AQyItem>();
	ItemToAdd->SetOwner(this);
	
	// Not rotated
	const FIntPoint BlockSize = InItemObject->BlockSize;
	
	for (int i = 0; i < Data.StorageSizeX * Data.StorageSizeY; i++)
	{
		if (HasSpace(GetTileLocation(i), BlockSize))
		{
			ChangeBlockStatus(GetTileLocation(i), BlockSize, true);
			ItemToAdd->Initialize(this, InItemObject, GetTileLocation(i), BlockSize, 1, false);
			Data.Items.Emplace(ItemToAdd);
			
			OutItem = ItemToAdd;
			return true;
		}
	}

	// Rotated
	const FIntPoint BlockSizeRotated = FIntPoint(BlockSize.Y, BlockSize.X);

	for (int i = 0; i < Data.StorageSizeX * Data.StorageSizeY; i++)
	{
		if (HasSpace(GetTileLocation(i), BlockSizeRotated))
		{
			ChangeBlockStatus(GetTileLocation(i), BlockSizeRotated, true);
			ItemToAdd->Initialize(this, InItemObject, GetTileLocation(i), BlockSizeRotated, 1, true);
			Data.Items.Emplace(ItemToAdd);
			
			OutItem = ItemToAdd;
			return true;
		}
	}
	
	// If inventory have no space, return false
	return false;
}

void AQyStorage::AddItem(AQyItem* InItem)
{
	ChangeBlockStatus(InItem->Data.ItemTransform.Location, InItem->Data.ItemTransform.Size, true);
	Data.Items.Emplace(InItem);
}

void AQyStorage::RemoveItem(AQyItem* InItem)
{
	if (!Data.Items.Contains(InItem))
	{
		PRINT(Red, "AQyStorage::RemoveItem can't find item.")
		return;
	}
	ChangeBlockStatus(InItem->Data.ItemTransform.Location, InItem->Data.ItemTransform.Size, false);
	Data.Items.Remove(InItem);
}

bool AQyStorage::ChangeBlockStatus(FIntPoint InLocation, FIntPoint InBlockSize, bool Status)
{
	if (!IsBlockInsideInventory(InLocation, InBlockSize))
	{
		PRINT(Red, "AQyStorage::ChangeBlockStatus block outside of inventory.")
		return false;
	}

	for (int i = 0; i < InBlockSize.X; i++)
	{
		for (int j = 0; j < InBlockSize.Y; j++)
		{
			const FIntPoint CurrentLocation = FIntPoint(InLocation.X + i, InLocation.Y + j);
			GetTile(CurrentLocation).HasItem = Status;
		}
	}

	return true;
}


bool AQyStorage::IsLocationInsideItem(FIntPoint InLocation, const AQyItem* InItem) const
{
	const FIntPoint MinLocation = InItem->Data.ItemTransform.Location;
	const FIntPoint MaxLocation = InItem->Data.ItemTransform.Location + InItem->Data.ItemTransform.Size - FIntPoint(1,1);

	return InLocation.X >= MinLocation.X && InLocation.X <= MaxLocation.X && InLocation.Y >= MinLocation.Y && InLocation.Y <= MaxLocation.Y;
}

bool AQyStorage::DoesThisStorageRequireCommit() const
{
	if (Data.StorageType == EStorageType::EquipmentStorage || Data.StorageType == EStorageType::OneItemStorage)
	{
		return true;
	}
	return false;
}

bool AQyStorage::IsDataReady() const
{
	return IsValid(this) && Data != FmStorageData();
}

// CHECK FUNCTION

// Only return true if all tile is available
bool AQyStorage::HasSpace(FIntPoint InLocation, FIntPoint InBlockSize) const
{
	if (Data.StorageType == EStorageType::OneItemStorage)
	{
		return !Data.Items.Num();
	}
	
	// Return false if the whole block is not inside inventory
	if (!IsBlockInsideInventory(InLocation, InBlockSize))
	{
		return false;
	}

	// Get occupy block
	TArray<FmInventoryTile> OccupyBlock;
	GetBlock(InLocation, InBlockSize, OccupyBlock);
	
	for (int i = 0; i < OccupyBlock.Num(); i++)
	{
		if (OccupyBlock[i].HasItem)
		{
			return false;
		}
	}
	return true;
}

// Only return true if all tile is available
bool AQyStorage::HasSpaceExcludeItem(FIntPoint InLocation, FIntPoint InSize, AQyItem* ExcludeItem) const
{
	if (Data.StorageType == EStorageType::OneItemStorage)
	{
		return !Data.Items.Num();
	}
	
	// Return false if there is 1 tile out of inventory
	// After this check, it can be sure that the whole block is inside
	if (!IsBlockInsideInventory(InLocation, InSize))
	{
		return false;
	}

	// Get occupy block
	TArray<FmInventoryTile> OccupyBlock;
	if (!GetBlock(InLocation, InSize, OccupyBlock)) {return false;}

	// Only try to get exclude block if excluded item belong to current inventory
	TArray<FmInventoryTile> ExcludeBlock;
	if (ExcludeItem->Data.ItemTransform.ParentStorage->Data.ID == Data.ID)
	{
		if (!GetBlock(ExcludeItem->Data.ItemTransform.Location, ExcludeItem->Data.ItemTransform.Size, ExcludeBlock))
			return false;
	}

	// For each occupy tile, if tile is not excluded, if has item, return false
	for (int i = 0; i < OccupyBlock.Num(); i++)
	{
		if (!ExcludeBlock.Contains(OccupyBlock[i]) && OccupyBlock[i].HasItem)
		{
			return false;
		}
	}
	return true;
}

// Safe to use. Can use with any location
bool AQyStorage::IsTileInsideInventory(FIntPoint InLocation) const
{
	if (InLocation.X < 0 || InLocation.X > Data.StorageSizeX - 1
		|| InLocation.Y < 0 || InLocation.Y > Data.StorageSizeY - 1)
	{
		return false;
	}
	return true;
}

bool AQyStorage::IsBlockInsideInventory(FIntPoint InLocation, FIntPoint InBlockSize) const
{
	if (InLocation.X < 0 || InLocation.X + InBlockSize.X  - 1 > Data.StorageSizeX - 1
	|| InLocation.Y < 0 || InLocation.Y + InBlockSize.Y - 1 > Data.StorageSizeY - 1)
	{
		return false;
	}
	return true;
}

// CALCULATE GETTER

// Careful when use. Will return default tile if tile is outside
FmInventoryTile AQyStorage::GetTileConst(FIntPoint InLocation) const
{
	// Return default if out of index
	if (!IsTileInsideInventory(InLocation))
	{
		return FmInventoryTile();
	}
	return Data.Tiles[Data.StorageSizeX * InLocation.Y + InLocation.X];
}

// Careful when use. Will return first index if tile is outside
FmInventoryTile& AQyStorage::GetTile(FIntPoint InLocation)
{
	// Return default if out of index
	if (!IsTileInsideInventory(InLocation))
	{
		PRINT(Red, "GetTile out of index.")
		return Data.Tiles[0];
	}
	return Data.Tiles[Data.StorageSizeX * InLocation.Y + InLocation.X];
}

// Return false if whole block is outside of inventory
// Return true if block is half-inside or all-inside
// Output all the tile it can get, even when not all-inside
bool AQyStorage::GetBlock(FIntPoint InLocation, FIntPoint InBlockSize, TArray<FmInventoryTile>& OutArray) const
{
	// Return false if whole block is outside of inventory
	if (InLocation.X  <= -InBlockSize.X || InLocation.X  >= Data.StorageSizeX - 1 + InBlockSize.X
		|| InLocation.Y  <= -InBlockSize.Y || InLocation.Y  >= Data.StorageSizeY - 1 + InBlockSize.Y)
	{
		PRINT(Red, "AQyStorage::GetBlock: Can't get any tile.")
		return false;
	}
	
	TArray<FmInventoryTile> ArrayToReturn;
	for (int i = 0; i < InBlockSize.X; i++)
	{
		for (int j = 0; j < InBlockSize.Y; j++)
		{
			const FIntPoint CurrentLocation = FIntPoint(InLocation.X + i, InLocation.Y + j);
			if (IsTileInsideInventory(CurrentLocation))
			{
				ArrayToReturn.Emplace(GetTileConst(CurrentLocation));
			}
		}
	}
	OutArray = ArrayToReturn;
	return true;
}

FIntPoint AQyStorage::GetTileLocation(int Index) const
{
	if (Index < 0 || Index >= Data.Tiles.Num())
	{
		PRINT(Red, "AQyStorage::GetTileLocation out of index.")
		return FIntPoint();
	}
	return FIntPoint(Index % Data.StorageSizeX, FMath::Floor(Index / Data.StorageSizeX));
}

const AQyItem* AQyStorage::GetItemByLocation(const FIntPoint InLocation) const
{
	for (const AQyItem* Item : Data.Items)
	{
		if (IsLocationInsideItem(InLocation, Item))
		{
			return Item;
		}
	}
	return nullptr;
}

bool AQyStorage::IsEmpty() const
{
	if (Data.Tiles.Num() == 0)
		return true;
	return false;
}

AQyCharacter* AQyStorage::TryGetQyCharacter() const
{
	if (GetOwner())
		return Cast<AQyCharacter>(GetOwner());
	return nullptr;
}

AQyPlayerController* AQyStorage::TryGetQyPlayerController() const
{
	if (TryGetQyCharacter())
	{
		return TryGetQyCharacter()->GetQyPlayerController();
	}
	return nullptr;
}

int AQyStorage::GetID() const
{
	return Data.ID;
}
