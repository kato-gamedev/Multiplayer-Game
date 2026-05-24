// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableInterface.h"
#include "Engine/StaticMeshActor.h"
#include "Chest.generated.h"

class AQyCharacter;
class UStorageManager;

UCLASS()
class LASTDROPGAME_API AChest : public AStaticMeshActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	
	AChest();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void BeginPlay() override;

	virtual void BeingInteracted(AQyCharacterBase* Interactor) override;
	
private:
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, meta=(AllowPrivateAccess="true"))
	UStorageManager* StorageManager;
public:

	// FUNCTION

	//- Getter
	UStorageManager* GetStorageManager() const;
};
