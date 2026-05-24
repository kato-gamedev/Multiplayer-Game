// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"


#include "QyAnimInstance.generated.h"

enum class EMovementDirection : uint8;
class AQyCharacter;
class AQyPlayerController;
class AQyPlayerState;
class UCharacterMovementComponent;

UCLASS()
class LASTDROPGAME_API UQyAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	
	// FUNCTION

	// Getter
	UFUNCTION(BlueprintCallable)
	AQyPlayerController* GetQyPlayerController() const;
	UFUNCTION(BlueprintCallable)
	AQyPlayerState* GetQyPlayerState() const;
	UFUNCTION(BlueprintCallable)
	AQyCharacter* GetQyCharacter() const;
};
