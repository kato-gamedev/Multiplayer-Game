// Copyright Nguyen Van Khiet - All Rights Reserved.


#include "QyWorldSettings.h"

#include "Engine/AssetManager.h"
#include "GlobalHeader/QyMacro.h"

TSubclassOf<UQyExperience> AQyWorldSettings::GetCurrentExperience() const
{
	return DefaultGameplayExperience;
}
