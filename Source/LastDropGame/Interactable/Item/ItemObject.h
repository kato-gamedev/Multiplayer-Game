// Fll out your copyright notice in the Description page of Project Settings.

#pragma once

// MY INCLUDE
#include "GameplayTagContainer.h"

// MUST INCLUDE
#include "CoreMinimal.h"
#include "ItemObject.generated.h"

class AItemPickupActor;
class AItemEquipActor;

// This class inherited from UObject instead of UDataAsset because i needed to make child from it
// Item Object:  Item in CDO, have fixed variables
// Item Data:    Item in inventory, have dynamic variables
UCLASS(BlueprintType, Blueprintable)
class LASTDROPGAME_API AItemObject : public AActor
{
	GENERATED_BODY()

public:

	AItemObject();
	
	// VARIABLE
	
	// Blueprint CDO
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|CDO")
	TSubclassOf<AItemPickupActor> ItemPickupActorClass = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|CDO")
	TSubclassOf<AItemEquipActor> ItemEquipActorClass = nullptr;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|CDO")
	TSubclassOf<UAnimInstance> LinkedAnimLayer = nullptr;

	// Icon
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CPP|Icon")
	UMaterialInstance* Icon = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CPP|Icon")
	UMaterialInstance* IconRotated = nullptr;
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CPP|Icon")
	UMaterialInstance* QuickBarIcon = nullptr;
	
	// Collision
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Collision")
	TEnumAsByte<ECollisionChannel> CollisionChannel = ECC_Vehicle;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Collision")
	TEnumAsByte<ECollisionChannel> WeaponHitChannel = ECC_Vehicle;
	
	// ABSTRACT VARIABLE
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Abstract")
	FIntPoint BlockSize = FIntPoint();
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Abstract")
	FGameplayTagContainer GameplayTag = FGameplayTagContainer();
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Abstract")
	int StackLimit = 1;
};
