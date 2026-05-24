// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

class LASTDROPGAME_API OnlineHeader
{
public:
	static const FUniqueNetId* GetPlayerID(const APlayerController* PlayerController)
	{
		if (const ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
			return LocalPlayer->GetPreferredUniqueNetId().GetUniqueNetId().Get();
		return nullptr;
	}
};
