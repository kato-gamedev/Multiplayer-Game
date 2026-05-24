// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "Components/ActorComponent.h"
#include "QyCharacterInputComponent.generated.h"


class AQyCharacter;

/*
 * Call InitializeCharacterInput() in the ACharacter::SetupPlayerInputComponent
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LASTDROPGAME_API UQyCharacterInputComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	void InitializeCharacterInput(UInputComponent* PlayerInputComponent);
	void Look(const FInputActionValue& Value);
	void Move(const FInputActionValue& Value);
	
	ACharacter* GetCharacter() const;
};