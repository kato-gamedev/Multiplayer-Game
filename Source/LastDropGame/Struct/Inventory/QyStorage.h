#pragma once

// MY INCLUDE
#include "GlobalHeader/QyGameplayTag.h"
#include "Struct/Data/FmStorageData.h"
#include "Struct/Inventory/FmInventoryTile.h"

// MUST INCLUDE
#include "QyStorage.generated.h"

class AQyCharacter;
class UStorageWidget;
class UItemWidget;
class AQyPlayerController;
class UMainWidget;
class UInventoryManager;
class AQyItem;

UCLASS()
class AQyStorage : public AActor
{
	GENERATED_BODY()
	
public:
	
	AQyStorage();
	void Initialize(int InStorageSizeX, int InStorageSizeY, int InTileSize, EStorageType InStorageType,
		FGameplayTag InStorageItemType, AQyCharacter* OptionalOpener = nullptr);
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;
	
	// VARIABLE
	
	//- Variable that change the widget
	UPROPERTY(ReplicatedUsing=OnRep_Data, BlueprintReadOnly)
	FmStorageData Data;
	UFUNCTION()
	void OnRep_Data();
	void Timer_TryCreateStorageWidget();

	//- Not replicated
	UPROPERTY(BlueprintReadWrite)
	bool HasDisplayingWidget;
	
	// FUNCTION

	//- Main function
	bool TryAddItem(AItemObject* InItemObject, AQyItem*& OutItem); // Happen on server
	void AddItem(AQyItem* InItem); // Happen on server
	void RemoveItem(AQyItem* InItem); // Happen on server
	bool ChangeBlockStatus(FIntPoint InLocation, FIntPoint InBlockSize, bool Status); // Happen on server
	
	//- Check function
	bool HasSpace(FIntPoint InLocation, FIntPoint InBlockSize) const;
	bool HasSpaceExcludeItem(FIntPoint InLocation, FIntPoint InSize, AQyItem* ExcludeItem) const;
	bool IsTileInsideInventory(FIntPoint InLocation) const;
	bool IsBlockInsideInventory(FIntPoint InLocation, FIntPoint InBlockSize) const;
	bool IsEmpty() const;

	//- Calculate getter
	FmInventoryTile GetTileConst(FIntPoint InLocation) const;
	FmInventoryTile& GetTile(FIntPoint InLocation);
	bool GetBlock(FIntPoint InLocation, FIntPoint InBlockSize, TArray<FmInventoryTile>& OutArray) const;
	FIntPoint GetTileLocation(int Index) const;
	const AQyItem* GetItemByLocation(FIntPoint InLocation) const;
	bool IsLocationInsideItem(FIntPoint InLocation, const AQyItem* InItem) const;
	
	//- Getter
	bool DoesThisStorageRequireCommit() const;
	bool IsDataReady() const;
	AQyCharacter* TryGetQyCharacter() const;
	AQyPlayerController* TryGetQyPlayerController() const;

	UFUNCTION(BlueprintCallable)
	int GetID() const;
};
