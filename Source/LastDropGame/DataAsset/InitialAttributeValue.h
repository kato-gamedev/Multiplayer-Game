// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AttributeSet.h"

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "InitialAttributeValue.generated.h"

UCLASS()
class LASTDROPGAME_API UInitialAttributeValue : public UDataAsset
{
	GENERATED_BODY()
public:

	UPROPERTY(EditDefaultsOnly, meta=(ForceInlineRow))
	TMap<FGameplayAttribute, float> AttributeBaseValues;
};
