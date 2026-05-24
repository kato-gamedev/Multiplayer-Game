// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "QyAnimNotifyState.generated.h"

// Forward declare
class UQyAnimInstance;
class AQyPlayerState;
class AQyCharacter;
class AQyPlayerController;

UCLASS()
class LASTDROPGAME_API UQyAnimNotifyState : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	
	// External connection
	UPROPERTY(BlueprintReadWrite, Category = "CPP|External Connection")
	UQyAnimInstance* QyAnimInstance;
	UPROPERTY(BlueprintReadWrite, Category = "CPP|External Connection")
	AQyPlayerController* QyPlayerController;
	UPROPERTY(BlueprintReadWrite, Category = "CPP|External Connection")
	AQyCharacter* QyCharacter;
	UPROPERTY(BlueprintReadWrite, Category = "CPP|External Connection")
	AQyPlayerState* QyPlayerState;

	UFUNCTION(BlueprintCallable)
	void SetExternalConnection(USkeletalMeshComponent* InSkeletalMeshComponent);
};
