// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

#include "QyInputConfiguration.generated.h"

class UInputMappingContext;
class UInputAction;

/*
 * Primary actions for configuration:
 * - Move
 * - Look
 */

UCLASS()
class LASTDROPGAME_API UQyInputConfiguration : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	UInputMappingContext* DefaultMappingContext;
	UPROPERTY(EditDefaultsOnly, meta=(ForceInlineRow))
	TMap<FGameplayTag, UInputAction*> Configuration;

	UInputAction* FindActionFromTag(const FGameplayTag& Tag);
};