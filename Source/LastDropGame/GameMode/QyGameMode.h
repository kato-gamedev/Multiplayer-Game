// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "QyGameMode.generated.h"

namespace UE::GameFeatures
{
	struct FResult;
}

class UQyExperience;
/**
 * 
 */
UCLASS()
class LASTDROPGAME_API AQyGameMode : public AGameMode
{
	GENERATED_BODY()

	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(ReplicatedUsing=OnRep_CurrentExperience)
	TSubclassOf<UQyExperience> CurrentExperience;

	int NumGameFeaturePluginsLoading = 0;
	
	UFUNCTION()
	void OnRep_CurrentExperience();
	void StartExperienceLoad();
	void OnGameFeaturePluginLoadComplete(const UE::GameFeatures::FResult& Result);
	void OnExperienceFullLoadCompleted();
};
