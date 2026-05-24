// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMeshActor.h"
#include "Interactable/InteractableInterface.h"
#include "ItemPickupActor.generated.h"

class AItemObject;

UCLASS()
class LASTDROPGAME_API AItemPickupActor : public AStaticMeshActor, public IInteractableInterface
{
	GENERATED_BODY()

public:

	AItemPickupActor();
	virtual void BeginPlay() override;
	virtual void BeingInteracted(AQyCharacterBase* Interactor) override;
	
	// UPROPERTY VARIABLE

	// Item
	UPROPERTY(EditDefaultsOnly, Category = "CPP")
	TSubclassOf<AItemObject> ItemObjectClass;
};
