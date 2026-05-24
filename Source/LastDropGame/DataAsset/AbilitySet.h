// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GAS/QyGameplayAbility.h"
#include "AbilitySet.generated.h"

UCLASS()
class LASTDROPGAME_API UAbilitySet : public UDataAsset
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<UQyGameplayAbility>> AbilitiesToGive;
};
