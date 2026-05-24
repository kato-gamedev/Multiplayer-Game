// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StorageManager.generated.h"


class AItemObject;
class AItemEquipActor;
class AQyCharacter;
class AQyStorage;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LASTDROPGAME_API UStorageManager : public UActorComponent
{
	GENERATED_BODY()

public:
	
	UStorageManager();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	void CreateStorage();
	virtual void BeginPlay() override;

	// VARIABLE
	
	UPROPERTY(Replicated, BlueprintReadWrite)
	AQyStorage* Storage;
	
	//-
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	int StorageSizeX;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	int StorageSizeY;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP")
	int TileSize;

	//- Initialize
	UPROPERTY(EditAnywhere, Category = "CPP")
	TArray<TSubclassOf<AItemObject>> InitialInventoryItem;
	
	// FUNCTION

	//- Inventory
	void TryAddItem(AItemObject* InItemObject) const; // Happen on server
	

	void CheckMissingVariable() const;
};
