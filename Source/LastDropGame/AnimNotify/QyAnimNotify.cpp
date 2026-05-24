// Fill out your copyright notice in the Description page of Project Settings.

#include "AnimNotify/QyAnimNotify.h"
// My include
#include "Character/QyAnimInstance.h"
#include "Character/QyCharacter.h"


void UQyAnimNotify::SetExternalConnection(USkeletalMeshComponent* InSkeletalMeshComponent)
{
	QyAnimInstance = Cast<UQyAnimInstance>(InSkeletalMeshComponent->GetAnimInstance());
	if (QyAnimInstance)
	{
		QyCharacterBase = Cast<AQyCharacterBase>(QyAnimInstance->TryGetPawnOwner());
	}
}
