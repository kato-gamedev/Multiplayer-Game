// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NewBaseCharacter.generated.h"

class UQyCharacterInputComponent;

UCLASS()
class LASTDROPGAME_API ANewBaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	
	ANewBaseCharacter();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// COMPONENT

	
	// VARIABLE
	
	// For debugging
	UPROPERTY(BlueprintReadOnly, Category="Debug")
	bool MyHasAuthority;
	UPROPERTY(BlueprintReadOnly, Category="Debug")
	bool MyIsLocallyControlled;
};