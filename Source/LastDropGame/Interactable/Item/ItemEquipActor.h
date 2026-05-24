// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMeshActor.h"
#include "Interactable/InteractableInterface.h"
#include "Interactable/Item/ItemObject.h"
#include "ItemEquipActor.generated.h"

class UNiagaraSystem;
class UNiagaraComponent;
class UCapsuleComponent;
// PREDEFINED CLASSES
class AItemObject;

UCLASS()
class LASTDROPGAME_API AItemEquipActor : public AStaticMeshActor
{
	GENERATED_BODY()
	
public:

	AItemEquipActor();
	virtual void BeginPlay() override;
	
	// VARIABLE
	
	//- Item
	UPROPERTY(EditDefaultsOnly, Category = "CPP")
	TSubclassOf<AItemObject> ItemObjectClass;
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "CPP")
	UCapsuleComponent* WeaponCapsule;

	UFUNCTION(CallInEditor, Category = "CPP")
	void FitCapsuleToMesh() const;
};
