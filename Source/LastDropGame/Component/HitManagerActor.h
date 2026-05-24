// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HitManagerActor.generated.h"

UCLASS()
class LASTDROPGAME_API AHitManagerActor : public AActor
{
	GENERATED_BODY()

public:

	AHitManagerActor();
	virtual void BeginPlay() override;

	// FUNCTION

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void OnCharacterHit(FVector HitterLocation);
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable)
	void OnCharacterDie();
};
