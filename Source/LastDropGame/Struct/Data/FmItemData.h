#pragma once
#include "GlobalHeader/QyStruct.h"

#include "FmItemData.generated.h"

class AQyCharacter;
class AItemEquipActor;
class AItemObject;
class AQyItem;
class AQyStorage;

// Item Object:  Item in CDO, have fixed variables
// Item Data:    Item in inventory, have dynamic variables
USTRUCT(BlueprintType)
struct FmItemData
{
	GENERATED_BODY()

	FmItemData();
	FmItemData(int InID, AQyStorage* InParentStorage, AItemObject* InItemObject,
		FIntPoint InLocation, FIntPoint InSize, int InQuantity, bool InIsRotated);
	
	// VARIABLE

	//- Pointer to CDO
	UPROPERTY(BlueprintReadOnly)
	AItemObject* ItemObject = nullptr;
	
	// Identify
	UPROPERTY(BlueprintReadOnly)
	int ID = 0;

	UPROPERTY(BlueprintReadWrite)
	FItemTransform ItemTransform = FItemTransform();
	UPROPERTY()
	FItemTransform LastCommitItemTransform = FItemTransform();
	UPROPERTY()
	AQyStorage* LastOperationStorage = nullptr;
	UPROPERTY(BlueprintReadOnly)
	bool bIsInQuickBar = false;
	UPROPERTY(BlueprintReadOnly)
	bool bIsDeleted = false;
	
	//- Property
	
	UPROPERTY(BlueprintReadOnly)
	int Quantity = 0;
	UPROPERTY(BlueprintReadWrite)
	bool IsBeingEquipped =  false;
	UPROPERTY(BlueprintReadOnly)
	bool RequireCommit = false;
	
	// OPERATOR
	bool operator==(const FmItemData&) const = default;
	FmItemData& operator=(const FmItemData&) = default;
};