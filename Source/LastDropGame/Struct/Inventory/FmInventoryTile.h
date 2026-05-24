#pragma once

// MY INCLUDE
#include "GlobalHeader/QyEnum.h"

// MUST INCLUDE
#include "CoreMinimal.h"
#include "FmInventoryTile.generated.h"

class AQyItem;
class AItemEquipActor;
class AItemObject;

USTRUCT(BlueprintType)
struct FmInventoryTile
{
	GENERATED_BODY()

	FmInventoryTile();
	FmInventoryTile(int InSlotIndex);
	
	// VARIABLE

	UPROPERTY()
	int SlotIndex;
	UPROPERTY()
	bool HasItem;

	// FUNCTION

	// OPERATOR
	bool operator==(const FmInventoryTile& Other) const
	{
		return Other.SlotIndex == SlotIndex
		&& Other.HasItem == HasItem;
	}
};