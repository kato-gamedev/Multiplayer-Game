// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "QyExperience.generated.h"

class UQyPawnData;
class UAbilitySet;
class UInitialAttributeValue;
class UQyAttributeSet;
class UAbilityTagRelationship;

UCLASS(BlueprintType, Const)
class LASTDROPGAME_API UQyExperience : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** The default pawn class to spawn for players */
	//@TODO: Make soft?
	UPROPERTY(EditDefaultsOnly, Category=Gameplay)
	UQyPawnData* PawnData;
	// List of Game Feature Plugins this experience wants to have active
	UPROPERTY(EditDefaultsOnly, Category = Gameplay)
	TArray<FString> GameFeaturesToEnable;

	UPROPERTY(EditDefaultsOnly, Category = "CPP|Data Asset")
	UAbilitySet* InitialAbilitySet = nullptr;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Data Asset")
	UInitialAttributeValue* InitialAttributeValue = nullptr;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Data Asset")
	UAbilityTagRelationship* AbilityTagRelationship = nullptr;
	UPROPERTY(BlueprintReadOnly, Category = "CPP|Data Asset")
	UQyAttributeSet* QyAttributeSet = nullptr;
};
