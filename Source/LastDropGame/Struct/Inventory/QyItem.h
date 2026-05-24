#pragma once

// MY INCLUDE

// MUST INCLUDE
#include "CoreMinimal.h"
#include "GlobalHeader/QyDelegate.h"
#include "Struct/Data/FmItemData.h"
#include "QyItem.generated.h"


// This struct represent an item when it's inside the inventory.
// Size can differ from base item object
// Of course, it has own location and quantity
UCLASS(BlueprintType)
class LASTDROPGAME_API AQyItem : public AActor
{
	GENERATED_BODY()
	
public:
	
	AQyItem();
	void Initialize(AQyStorage* InParentStorage, AItemObject* InItemObject,
	FIntPoint InLocation, FIntPoint InSize, int InQuantity, bool InIsRotated);
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	// VARIABLE
	
	//- Variable that change the widget
	//-- Write permission is only for set equip status
	
	UPROPERTY(ReplicatedUsing=OnRep_Data, BlueprintReadWrite)
	FmItemData Data;

	UFUNCTION()
	void OnRep_Data();
	void Timer_TryDisplayData();
	void RefreshItem(AQyCharacter* QyCharacter);

	bool IsParentDataAndWorldPlayerReady() const;
	AQyCharacter* GetWorldPlayer() const;

	//- Local variable
	UPROPERTY(BlueprintReadOnly)
	int Hotkey = 0;
};
