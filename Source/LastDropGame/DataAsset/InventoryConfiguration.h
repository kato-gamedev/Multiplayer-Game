// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "InventoryConfiguration.generated.h"

class AItemObject;

UCLASS()
class LASTDROPGAME_API UInventoryConfiguration : public UDataAsset
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AItemObject> EquippedWeapon;
	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<AItemObject>> InitialInventoryItem;
};
