// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "QyClothingSlot.generated.h"

class AQyItem;

UCLASS()
class LASTDROPGAME_API AQyClothingSlot : public AActor
{
	GENERATED_BODY()
public:

	AQyClothingSlot();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// VARIABLE

	//-
	UPROPERTY()
	AQyItem* Item;
};
