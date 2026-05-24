// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "QyAnimNotify.generated.h"

class AQyCharacterBase;
class UQyAnimInstance;

UCLASS()
class LASTDROPGAME_API UQyAnimNotify : public UAnimNotify
{
	GENERATED_BODY()
	
public:
	
	// External connection
	UPROPERTY(BlueprintReadWrite, Category = "CPP|External Connection")
	UQyAnimInstance* QyAnimInstance;
	UPROPERTY(BlueprintReadWrite, Category = "CPP|External Connection")
	AQyCharacterBase* QyCharacterBase;

	UFUNCTION(BlueprintCallable)
	void SetExternalConnection(USkeletalMeshComponent* InSkeletalMeshComponent);
};
