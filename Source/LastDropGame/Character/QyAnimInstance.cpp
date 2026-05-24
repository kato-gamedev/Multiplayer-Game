// Fill out your copyright notice in the Description page of Project Settings.

// MUST INCLUDE
#include "Character/QyAnimInstance.h"

// MY INCLUDE
#include "Character/QyCharacter.h"
#include "Player/QyPlayerController.h"
#include "Player/QyPlayerState.h"

AQyPlayerController* UQyAnimInstance::GetQyPlayerController() const
{
	if (TryGetPawnOwner())
		return TryGetPawnOwner()->GetController<AQyPlayerController>();
	return nullptr;
}

AQyPlayerState* UQyAnimInstance::GetQyPlayerState() const
{
	if (TryGetPawnOwner())
		return TryGetPawnOwner()->GetPlayerState<AQyPlayerState>();
	return nullptr;
}

AQyCharacter* UQyAnimInstance::GetQyCharacter() const
{
	if (TryGetPawnOwner())
		return Cast<AQyCharacter>(TryGetPawnOwner());
	return nullptr;
}
