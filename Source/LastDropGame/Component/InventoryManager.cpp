
// MUST INCLUDE
#include "Component/InventoryManager.h"

// MY INCLUDE
#include "StorageManager.h"
#include "GlobalHeader/QyEnum.h"
#include "Character/QyCharacter.h"
#include "DataAsset/InventoryConfiguration.h"
#include "Player/QyPlayerController.h"
#include "Player/QyPlayerState.h"

#include "Interactable/Item/ItemEquipActor.h"
#include "Widget/MainWidget.h"
#include "GlobalHeader/QyMacro.h"
#include "Net/UnrealNetwork.h"
#include "Struct/Inventory/QyStorage.h"
#include "Struct/Inventory/QyStorage.h"


// UInventoryManager::UInventoryManager()
// {
// 	SetIsReplicatedByDefault(true);
// 	
// 	InventoryStorage = nullptr;
// 	EquipmentStorage = nullptr;
// 	StorageArray = TArray<AQyStorage*>();
// 	ExternalStorageArray = TArray<AQyStorage*>();
// 	QuickBar = TMap<int, AQyItem*>();
// }
//
// void UInventoryManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
// {
// 	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
//
// 	DOREPLIFETIME(UInventoryManager, InventoryStorage);
// 	DOREPLIFETIME(UInventoryManager, EquipmentStorage);
// 	DOREPLIFETIME(UInventoryManager, StorageArray);
// 	DOREPLIFETIME_CONDITION(UInventoryManager, ExternalStorageArray, COND_OwnerOnly);
// }
//
// /* Run on server
//  * Support
//  * Player:  Yes
//  * AI:      Yes
// */
// void UInventoryManager::CreateStorage()
// {
// 	// Create inventory storage
// 	InventoryStorage = GetWorld()->SpawnActor<AQyStorage>();
// 	InventoryStorage->SetOwner(GetCharacter());
// 	InventoryStorage->Initialize(InventorySizeX, InventorySizeY, TileSize, EStorageType::InventoryStorage, TAG_Item_Type_None, GetCharacter());
// 	StorageArray.Emplace(InventoryStorage);
// 	
// 	if (GetCharacter()->IsLocallyControlled())
// 		InventoryStorage->OnRep_Data();
//
// 	// Create equipment storage
// 	EquipmentStorage = GetWorld()->SpawnActor<AQyStorage>();
// 	EquipmentStorage->SetOwner(GetCharacter());
// 	EquipmentStorage->Initialize(BackSizeX, BackSizeY, TileSize, EStorageType::EquipmentStorage, TAG_Item_Type_None, GetCharacter());
// 	StorageArray.Emplace(EquipmentStorage);
//
// 	if (GetCharacter()->IsLocallyControlled())
// 		EquipmentStorage->OnRep_Data();
//
// 	GetCharacter()->Server_AddAndInstantEquipItem(GetCharacter()->InventoryConfiguration->EquippedWeapon);
// 	// Add initial items
// 	for (const TSubclassOf<AItemObject> ItemObjectClass : GetCharacter()->InventoryConfiguration->InitialInventoryItem)
// 	{
// 		if (ItemObjectClass)
// 		{
// 			TryAddItem(ItemObjectClass.GetDefaultObject());
// 		}
// 	}
// }
//
// void UInventoryManager::BeginPlay()
// {
// 	Super::BeginPlay();
//
// 	CheckMissingVariable();
//
// 	if (GetOwner()->HasAuthority())
// 	{
// 		CreateStorage();
// 	}
// }
//
// void UInventoryManager::Server_TryOpenStorage_Implementation(AQyStorage* InStorage)
// {
// 	if (!ExternalStorageArray.Contains(InStorage))
// 	{
// 		// Add current player to the storage's Opener list
// 		InStorage->Data.Openers.Emplace(GetCharacter());
// 		
// 		// Change the tile size to match player's tile size, but i could change this feature later
// 		InStorage->Data.TileSize = TileSize;
// 		
// 		// Add storage struct to arrays
// 		StorageArray.Emplace(InStorage);
// 		ExternalStorageArray.Emplace(InStorage);
//
// 		// Refresh the the loot storage on server
// 		if (GetCharacter()->IsLocallyControlled())
// 		{
// 			OnRep_ExternalStorageArray();
// 			InStorage->OnRep_Data();
// 		}
// 	}
// }
//
// void UInventoryManager::Server_ClearExternalStorage_Implementation()
// {
// 	for (AQyStorage* Storage : ExternalStorageArray)
// 	{
// 		StorageArray.Remove(Storage);
// 		Storage->Data.Openers.Remove(GetCharacter());
// 	}
// 	ExternalStorageArray.Empty();
// 	
// 	if (GetCharacter()->IsLocallyControlled())
// 		OnRep_ExternalStorageArray();
// }
//
// void UInventoryManager::OnRep_ExternalStorageArray()
// {
// 	if (ExternalStorageArray.Num() > 0)
// 	{
// 		GetCharacter()->GetQyPlayerController()->SetInventoryVisibility(EInventoryState::Open);
// 		GetCharacter()->GetQyPlayerController()->ExternalStorageState = EExternalStorageState::HaveExternalStorage;
// 	}
// }
//
// void UInventoryManager::MarkAsExternalStorage() const
// {
// 	InventoryStorage->Data.StorageType = EStorageType::ExternalStorage;
// 	EquipmentStorage->Data.StorageType = EStorageType::ExternalStorage;
// }
//
// /* Support
//  * Player:  Yes
//  * AI:      Yes
// */
// bool UInventoryManager::TryAddItem(AItemObject* InItemObject)
// {
// 	AQyItem* ItemAdded;
// 	
// 	if (InventoryStorage->TryAddItem(InItemObject, ItemAdded))
// 	{
// 		if (ItemAdded)
// 		{
// 			if (GetCharacter()->IsLocallyControlled())
// 				ItemAdded->OnRep_Data();
// 			return true;
// 		}
// 	}
// 	if (EquipmentStorage->TryAddItem(InItemObject, ItemAdded))
// 	{
// 		if (ItemAdded)
// 		{
// 			ItemAdded->Data.bIsInQuickBar = true;
// 			if (GetCharacter()->IsLocallyControlled())
// 				ItemAdded->OnRep_Data();
// 			return true;
// 		}
// 	}
// 	return false;
// }
//
// /* Support
//  * Player:  Yes
//  * AI:      No
// */
// bool UInventoryManager::TryAddItemToBack(AItemObject* InItemObject, AQyItem* OutItem)
// {
// 	// Try add item into back inventory
// 	if (EquipmentStorage->TryAddItem(InItemObject, OutItem))
// 	{
// 		if (OutItem)
// 		{
// 			OutItem->Data.bIsInQuickBar = true;
// 			if (GetCharacter()->IsLocallyControlled())
// 			{
// 				OutItem->OnRep_Data();
// 			}
// 		}
// 	}
// 	// If both fail return false
// 	return false;
// }
//
// void UInventoryManager::TryMorphItemToTile(int InItemID, FItemTransform TargetItemTransform)
// {
// 	// // If commit is required, only move in client
// 	// if (TargetItemTransform.ParentStorage->DoesThisStorageRequireCommit())
// 	// {
// 	// 	Local_TryMorphItemToTile(InItemID, TargetItemTransform);
// 	// }
// 	//
// 	// // If commit is not required, move item in server
// 	// else
// 	// {
// 	// 	Server_TryMorphItemToTile(InItemID, TargetItemTransform);
// 	// }
// }
//
// void UInventoryManager::Local_TryMorphItemToTile(int InItemID, const FItemTransform& TargetItemTransform)
// {
// 	// AQyItem* InItem = GetItemByID(InItemID);
// 	// AQyStorage* BeginStorage = InItem->Data.ItemTransform.ParentStorage;
// 	// AQyStorage* TargetStorage = TargetItemTransform.ParentStorage;
// 	// const EStorageType BeginStorageType = BeginStorage->Data.StorageType;
// 	// const EStorageType TargetStorageType = TargetStorage->Data.StorageType;
// 	// if (TargetStorage->HasSpaceExcludeItem(TargetItemTransform.Location, TargetItemTransform.Size, InItem))
// 	// {
// 	// 	// Remove item in old parent storage
// 	// 	InItem->Data.ItemTransform.ParentStorage->RemoveItem(InItem);
// 	// 	InItem->Data.RequireCommit = true;
// 	//
// 	// 	// Add item to new parent storage
// 	// 	//- Change variable before add so ChangeBlockStatus work properly
// 	// 	if (BeginStorageType == EStorageType::ExternalStorage)
// 	// 		InItem->Data.LastOperationStorage = BeginStorage;
// 	// 	else
// 	// 		InItem->Data.LastOperationStorage = TargetStorage;
// 	// 	InItem->Data.ItemTransform = TargetItemTransform;
// 	// 		
// 	// 	TargetStorage->AddItem(InItem);
// 	// 		
// 	// 	InItem->RefreshItem(GetCharacter());
// 	// }
// }
//
// /* Support
//  * Player:  Yes
//  * AI:      No
// */
// void UInventoryManager::Server_TryMorphItemToTile_Implementation(int InItemID, const FItemTransform& TargetItemTransform)
// {
// 	// Local variable
// 	AQyItem* InItem = GetItemByID(InItemID);
// 	AQyStorage* BeginStorage = InItem->Data.ItemTransform.ParentStorage;
// 	AQyStorage* TargetStorage = TargetItemTransform.ParentStorage;
// 	const EStorageType BeginStorageType = BeginStorage->Data.StorageType;
// 	const EStorageType TargetStorageType = TargetStorage->Data.StorageType;
// 	//- Copy item data to check if unchanged
// 	const FmItemData InitialItemDataCopy = InItem->Data;
// 	
// 	if (!TargetStorage->HasSpaceExcludeItem(TargetItemTransform.Location, TargetItemTransform.Size, InItem))
// 	{
// 		ForceItemOnRep_ClientOwner(InItem);
// 		ForceItemOnRep_IfServerPlayerRelevant(InItem);
// 		return;
// 	}
//
// 	// Change the quick bar if needed
// 	if (TargetStorageType == EStorageType::EquipmentStorage)
// 		InItem->Data.bIsInQuickBar = true;
// 	else if (BeginStorageType == EStorageType::EquipmentStorage)
// 		InItem->Data.bIsInQuickBar = false;
// 	
// 	// Remove item in old parent storage
// 	InItem->Data.ItemTransform.ParentStorage->RemoveItem(InItem);
// 	if (TargetItemTransform.ParentStorage->DoesThisStorageRequireCommit())
// 		InItem->Data.RequireCommit = true;
// 	else
// 		InItem->Data.RequireCommit = false;
//
// 	// Add item to new parent storage
// 	//- Change variable before add so ChangeBlockStatus work properly
// 	if (BeginStorageType == EStorageType::ExternalStorage)
// 		InItem->Data.LastOperationStorage = BeginStorage;
// 	else
// 		InItem->Data.LastOperationStorage = TargetStorage;
// 	InItem->Data.ItemTransform = TargetItemTransform;
// 	
// 	TargetStorage->AddItem(InItem);
//
// 	// Now OnRep will fire if item changed
//
// 	// If item not changed, force OnRep on clients
// 	if (InItem->Data == InitialItemDataCopy)
// 	{
// 		ForceItemOnRep_ClientOwner(InItem);
// 	}
//
// 	// Force OnRep because Host player doesn't have OnRep by default
// 	ForceItemOnRep_IfServerPlayerRelevant(InItem);
// }
//
// void UInventoryManager::CommitAllItem_Implementation()
// {
// 	for (AQyItem* Item : GetAllInternalItem())
// 	{
// 		if (Item->Data.RequireCommit == true)
// 		{
// 			Item->Data.RequireCommit = false;
// 			
// 			// Force OnRep because Host player doesn't have OnRep by default
// 			ForceItemOnRep_IfServerPlayerRelevant(Item);
// 		}
// 	}
//
// }
//
// void UInventoryManager::ResetAllNonCommitItem()
// {
// 	for (AQyItem* Item : GetAllInternalItem())
// 	{
// 		if (Item->Data.RequireCommit == true)
// 		{
// 			// I don't have to change commit, Morph() auto do this
// 			Server_TryMorphItemToTile(Item->Data.ID, Item->Data.LastCommitItemTransform);
// 		}
// 	}
// }
//
// /* Support
//  * Player:  Yes
//  * AI:      No
// */
// void UInventoryManager::Server_RemoveItem_Implementation(int ItemID, bool ShouldSpawnItem)
// {
// 	AQyItem* InItem = GetItemByID(ItemID);
// 	if (!InItem)
// 	{
// 		PRINT(Red, "UInventoryManager::Server_RemoveItem: parameter is nullptr.")
// 		return;
// 	}
//
// 	// Try spawn item
// 	if (ShouldSpawnItem)
// 	{
// 		GetCharacter()->Server_SpawnItem(InItem);
// 	}
// 	if (InItem->Data.ItemTransform.ParentStorage->Data.StorageType == EStorageType::EquipmentStorage)
// 	{
// 		InItem->Data.bIsInQuickBar = false;
// 	}
//
// 	// Remove the item from the storage
// 	InItem->Data.ItemTransform.ParentStorage->RemoveItem(InItem);
// 	InItem->Data.bIsDeleted = true;
//
// 	// Force OnRep because Host player doesn't have OnRep by default
// 	ForceItemOnRep_IfServerPlayerRelevant(InItem);
// }
//
// /*
//  * Support
//  * Player:  Yes
//  * AI:      No
// */
// bool UInventoryManager::TryAddItemToQuickBar(AQyItem* InItem)
// {
// 	if (!InItem)
// 		return false;
// 	
// 	if (QuickBar.Contains(InItem->Hotkey))
// 		return false;
//
// 	if (InItem->Data.RequireCommit == true)
// 		return false;
//
// 	for (int i = 1; i < QuickBarSize; i++)
// 	{
// 		if (!QuickBar.Contains(i))
// 		{
// 			QuickBar.Emplace(i, InItem);
// 			InItem->Hotkey = i;
// 			return true;
// 		}
// 	}
//
// 	return true;
// }
//
// /* Run on both client and server
//  * Support
//  * Player:  Yes
//  * AI:      No
// */
// bool UInventoryManager::TryRemoveItemFromQuickBar(AQyItem* InItem)
// {
// 	if (!InItem)
// 		return false;
// 	
// 	if (!QuickBar.Contains(InItem->Hotkey))
// 		return false;
//
// 	QuickBar.Remove(InItem->Hotkey);
// 	InItem->Hotkey = 0;
// 	if (InItem->Data.IsBeingEquipped)
// 	{
// 		GetCharacter()->B1_UnequipCurrentItem();
// 	}
// 	return true;
// }
//
// void UInventoryManager::ForceItemOnRep_ClientOwner(AQyItem* InItem)
// {
// 	if (!GetCharacter()->IsLocallyControlled())
// 	{
// 		Client_ForceItemOnRep(InItem);
// 	}
// }
//
// // Use this when no data required. For now, i am only using this to toggle visibility when item is hidden
// // during morphing. Now +refresh when no Data changes, so OnRep wont fire
// void UInventoryManager::Client_ForceItemOnRep_Implementation(AQyItem* InItem)
// {
// 	InItem->OnRep_Data();
// }
//
// void UInventoryManager::ForceItemOnRep_IfServerPlayerRelevant(AQyItem* InItem) const
// {
// 	AQyPlayerController* WorldPlayerController = Cast<AQyPlayerController>(GetWorld()->GetFirstPlayerController());
// 	if (WorldPlayerController && WorldPlayerController->PlayerConnectionType == EPlayerConnectionType::ServerPlayer)
// 	{
// 		AQyCharacter* WorldCharacter = WorldPlayerController->GetCharacter();
// 		if (InItem->Data.LastOperationStorage->Data.Openers.Contains(WorldCharacter)
// 			|| InItem->Data.ItemTransform.ParentStorage->Data.Openers.Contains(WorldCharacter))
// 		{
// 			InItem->OnRep_Data();
// 		}
// 	}
// }
//
// AQyStorage* UInventoryManager::GetInventoryByType(EStorageType InStorageType) const
// {
// 	switch (InStorageType)
// 	{
// 	case EStorageType::InventoryStorage:
// 		return InventoryStorage;
// 	case EStorageType::EquipmentStorage:
// 		return EquipmentStorage;
// 	default:
// 		break;
// 	}
// 	return InventoryStorage;
// }
//
// AQyStorage* UInventoryManager::GetStorageByID(int InStorageID) const
// {
// 	for (AQyStorage* Storage : StorageArray)
// 	{
// 		if (Storage->IsDataReady()) if (Storage->Data.ID == InStorageID)
// 		{
// 			return Storage;
// 		}
// 	}
// 	return nullptr;
// }
//
// AQyItem* UInventoryManager::GetItemByID(int InItemID) const
// {
// 	for (AQyStorage* Storage : StorageArray)
// 	{
// 		for (AQyItem* Item : Storage->Data.Items)
// 		{
// 			if (Item->Data.ID == InItemID)
// 			{
// 				return Item;
// 			}
// 		}
// 	}
// 	return nullptr;
// }
//
// TArray<AQyItem*> UInventoryManager::GetAllInternalItem()
// {
// 	TArray<AQyItem*> OutArray = TArray<AQyItem*>();
// 	for (AQyStorage* Storage : StorageArray)
// 	{
// 		for (AQyItem* Item : Storage->Data.Items)
// 		{
// 			OutArray.Emplace(Item);
// 		}
// 	}
// 	return OutArray;
// }
//
// // This thing is running on Mouse Tick
// int UInventoryManager::GetItemIdAtLocation(int InStorageID, FIntPoint Location) const
// {
// 	if (GetStorageByID(InStorageID))
// 	{
// 		if (const AQyItem* GotItem = GetStorageByID(InStorageID)->GetItemByLocation(Location))
// 		{
// 			return GotItem->GetUniqueID();
// 		}
// 	}
// 	return 0;
// }
//
// bool UInventoryManager::HasSpaceExcludeItem(int TargetStorageID, FIntPoint InLocation, FIntPoint InSize,
// 	int ExcludeItemID) const
// {
// 	if (const AQyStorage* CurrentStorage = GetStorageByID(TargetStorageID))
// 	{
// 		if (InventoryStorage && EquipmentStorage)
// 		{
// 			return CurrentStorage->HasSpaceExcludeItem(InLocation, InSize, GetItemByID(ExcludeItemID));
// 		}
// 	}
// 	return false;
// }
//
// void UInventoryManager::CheckMissingVariable() const
// {
// 	if (!InventorySizeX || !InventorySizeY || !BackSizeX || !BackSizeY
// 		|| !TileSize || !QuickBarSize || !QuickBarSlotSize)
// 	{
// 		PRINT(Red, "UInventoryManager: 1+ inventory spec is 0.")
// 	}
// }
//
// ACharacter* UInventoryManager::GetCharacter() const
// {
// 	if (GetOwner())
// 	{
// 		return Cast<ACharacter>(GetOwner());
// 	}
// 	return nullptr;
// }
//
// AController* UInventoryManager::GetController() const
// {
// 	if (GetCharacter())
// 	{
// 		return GetCharacter()->GetController();
// 	}
// 	return nullptr;
// }

