// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Input/QyInputConfiguration.h"

#include "QyPawnData.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Const)
class LASTDROPGAME_API UQyPawnData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	
	// Class to instantiate for this pawn (should usually derive from ALyraPawn or ALyraCharacter).
	UPROPERTY(EditDefaultsOnly, Category = "CPP")
	TSubclassOf<APawn> PawnClass;
	UPROPERTY(EditDefaultsOnly, Category = "CPP")
	UQyInputConfiguration* InputConfiguration;
};
