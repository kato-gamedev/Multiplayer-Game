// Copyright Nguyen Van Khiet - All Rights Reserved.


#include "QyGameMode.h"

#include "GameFeaturesSubsystem.h"
#include "QyExperience.h"
#include "QyWorldSettings.h"
#include "Character/QyPawnData.h"
#include "Engine/AssetManager.h"
#include "GlobalHeader/QyMacro.h"
#include "Net/UnrealNetwork.h"

void AQyGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);
	
	StartExperienceLoad();
}

void AQyGameMode::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, CurrentExperience);
}

void AQyGameMode::OnRep_CurrentExperience()
{
	StartExperienceLoad();
}

void AQyGameMode::StartExperienceLoad()
{
	if (!GetValid(Cast<AQyWorldSettings>(GetWorldSettings()))->GetCurrentExperience())
	{
		return;
	}
	AQyWorldSettings* CurrentWorldSettings = Cast<AQyWorldSettings>(GetWorldSettings());
	CurrentExperience = CurrentWorldSettings->GetCurrentExperience();

	// PAWN DATA
	if (UQyPawnData* CurrentPawnData = CurrentExperience.GetDefaultObject()->PawnData)
	{
		DefaultPawnClass = CurrentPawnData->PawnClass;
	}

	// GAME FEATURES
	TArray<FString> GameFeaturePluginURLs;
	
	for (const FString& PluginName : CurrentExperience.GetDefaultObject()->GameFeaturesToEnable)
	{
		FString PluginURL;
		if (UGameFeaturesSubsystem::Get().GetPluginURLByName(PluginName, /*out*/ PluginURL))
		{
			GameFeaturePluginURLs.AddUnique(PluginURL);
		}
		else
		{
			ensureMsgf(false, TEXT("OnExperienceLoadComplete failed to find plugin URL from PluginName %s for an experience - fix data, ignoring for this run"), *PluginName);
		}
	}

	// Load and activate the features
	NumGameFeaturePluginsLoading = GameFeaturePluginURLs.Num();
	if (NumGameFeaturePluginsLoading > 0)
	{
		for (const FString& PluginURL : GameFeaturePluginURLs)
		{
			UGameFeaturesSubsystem::Get().LoadAndActivateGameFeaturePlugin(PluginURL, FGameFeaturePluginLoadComplete::CreateUObject(this, &ThisClass::OnGameFeaturePluginLoadComplete));
		}
	}
	else
	{
		OnExperienceFullLoadCompleted();
	}
}

void AQyGameMode::OnGameFeaturePluginLoadComplete(const UE::GameFeatures::FResult& Result)
{
	// decrement the number of plugins that are loading
	NumGameFeaturePluginsLoading--;

	if (NumGameFeaturePluginsLoading == 0)
	{
		OnExperienceFullLoadCompleted();
	}
}

void AQyGameMode::OnExperienceFullLoadCompleted()
{
}
