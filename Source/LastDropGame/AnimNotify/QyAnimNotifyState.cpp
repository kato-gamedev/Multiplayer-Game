// Fill out your copyright notice in the Description page of Project Settings.

// Must include
#include "AnimNotify/QyAnimNotifyState.h"

// My include
#include "Character/QyAnimInstance.h"
#include "Character/QyCharacter.h"
#include "Player/QyPlayerController.h"
#include "Player/QyPlayerState.h"

void UQyAnimNotifyState::SetExternalConnection(USkeletalMeshComponent* InSkeletalMeshComponent)
{
	QyAnimInstance = Cast<UQyAnimInstance>(InSkeletalMeshComponent->GetAnimInstance());
	if (QyAnimInstance)
	{
		QyCharacter = Cast<AQyCharacter>(QyAnimInstance->TryGetPawnOwner());
		QyPlayerController = QyCharacter->GetController<AQyPlayerController>();
		QyPlayerState = QyCharacter->GetPlayerState<AQyPlayerState>();
	}
}
