#pragma once

// MY INCLUDE

// MUST INCLUDE
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GlobalHeader/QyDelegate.h"
#include "InventoryManager.generated.h"

struct FItemTransform;
class AItemObject;
class UStorageManager;
class AQyStorage;
class AQyCharacterBase;
class AItemEquipActor;
enum class EStorageType : uint8;
class AQyPlayerController;
class AQyCharacter;
class AQyPlayerState;
class AQyStorage;
class AQyItem;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LASTDROPGAME_API UInventoryManager : public UActorComponent
{
	GENERATED_BODY()
	
public:

	// // OVERRIDE
	// UInventoryManager();
	// virtual void BeginPlay() override;
	// virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	// void CreateStorage();
	//
	// // DELEGATE
	//
	// //- Storage
	// UPROPERTY(BlueprintAssignable)
	// FOnRefreshStorageSignature OnRefreshStorageDelegate;
	// UPROPERTY(BlueprintAssignable)
	// FOnRemoveAllExternalStorageSignature OnRemoveAllExternalStorageDelegate;
	// //- Item
	// UPROPERTY(BlueprintAssignable)
	// FOnRefreshItemSignature OnRefreshItemDelegate;
	// //- Quick bar
	// UPROPERTY(BlueprintAssignable)
	// FOnRefreshQuickBarSignature OnRefreshQuickBarDelegate;
	// UPROPERTY(BlueprintAssignable)
	// FOnHighlightQuickBarItemSignature OnHighlightQuickBarItemDelegate;
	//
	// // VARIABLE
	//
	// //-
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Inventory")
	// int InventorySizeX;
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Inventory")
	// int InventorySizeY;
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Inventory")
	// int BackSizeX;
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Inventory")
	// int BackSizeY;
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Inventory")
	// int TileSize;
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Inventory")
	// int QuickBarSize;
	// UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Inventory")
	// int QuickBarSlotSize;
	//
	// //- Inventory
	// UPROPERTY(Replicated, BlueprintReadOnly)
	// AQyStorage* InventoryStorage;
	// UPROPERTY(Replicated, BlueprintReadOnly)
	// AQyStorage* EquipmentStorage;
	// UPROPERTY(Replicated, BlueprintReadOnly)
	// AQyStorage* HelmetStorage;
	//
	// UPROPERTY(Replicated)
	// TArray<AQyStorage*> StorageArray;
	// UPROPERTY(ReplicatedUsing=OnRep_ExternalStorageArray)
	// TArray<AQyStorage*> ExternalStorageArray;
	// UPROPERTY(BlueprintReadOnly, Category = "CPP")
	// TMap<int, AQyItem*> QuickBar;
	//
	// // ON REP
	//
	// UFUNCTION()
	// void OnRep_ExternalStorageArray();
	//
	// // FUNCTION
	//
	// UFUNCTION(Server, Reliable)
	// void Server_TryOpenStorage(AQyStorage* InStorage);
	//
	// //- Interaction
	// UFUNCTION(Server, Reliable)
	// void Server_ClearExternalStorage();
	// void MarkAsExternalStorage() const;
	//
	// //- Inventory
	// bool TryAddItem(AItemObject* InItemObject); // Happen on server
	// bool TryAddItemToBack(AItemObject* InItemObject, AQyItem* OutItem = nullptr); // Happen on server
	// UFUNCTION(BlueprintCallable, Server, Reliable)
	// void Server_RemoveItem(int ItemID, bool ShouldSpawnItem);
	//
	// UFUNCTION(BlueprintCallable)
	// void TryMorphItemToTile(int InItemID, FItemTransform TargetItemTransform);
	// void Local_TryMorphItemToTile(int InItemID, const FItemTransform& TargetItemTransform);
	// UFUNCTION(Server, Reliable, BlueprintCallable)
	// void Server_TryMorphItemToTile(int InItemID, const FItemTransform& TargetItemTransform);
	//
	// UFUNCTION(Server, Reliable, BlueprintCallable)
	// void CommitAllItem();
	// UFUNCTION(BlueprintCallable)
	// void ResetAllNonCommitItem();
	//
	// //- Local machine
	// bool TryAddItemToQuickBar(AQyItem* InItem);
	// bool TryRemoveItemFromQuickBar(AQyItem* InItem);
	// //-- For cosmetic
	// UFUNCTION(BlueprintCallable)
	// int GetItemIdAtLocation(int InStorageID, FIntPoint Location) const;
	// UFUNCTION(BlueprintCallable)
	// bool HasSpaceExcludeItem(int TargetStorageID, FIntPoint InLocation, FIntPoint InSize, int ExcludeItemID) const;
	//
	// //- Small function
	// void ForceItemOnRep_IfServerPlayerRelevant(AQyItem* InItem) const;
	// void ForceItemOnRep_ClientOwner(AQyItem* InItem);
	// //-- Play the C3 Refresh Item on Blueprint
	// UFUNCTION(Client, Reliable)
	// void Client_ForceItemOnRep(AQyItem* InItem);
	//
	// //- Getter
	// //-- Inventory getter
	// AQyStorage* GetInventoryByType(EStorageType InStorageType) const;
	// UFUNCTION(BlueprintCallable)
	// AQyStorage* GetStorageByID(int InStorageID) const;
	// UFUNCTION(BlueprintCallable)
	// AQyItem* GetItemByID(int InItemID) const;
	// TArray<AQyItem*> GetAllInternalItem();
	//
	// void CheckMissingVariable() const;
	// //-- Object getter
	// ACharacter* GetCharacter() const;
	// AController* GetController() const;
};
