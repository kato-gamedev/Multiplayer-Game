// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/WorldSettings.h"
#include "QyWorldSettings.generated.h"

class UQyExperience;

UCLASS()
class LASTDROPGAME_API AQyWorldSettings : public AWorldSettings
{
	GENERATED_BODY()
	
public:
	// The default experience to use when a server opens this map if it is not overridden by the user-facing experience
	UPROPERTY(EditDefaultsOnly, Category="CPP")
	TSubclassOf<UQyExperience> DefaultGameplayExperience;
	
	// Returns the default experience to use when a server opens this map if it is not overridden by the user-facing experience
	TSubclassOf<UQyExperience> GetCurrentExperience() const;
};
