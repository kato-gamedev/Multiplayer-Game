// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "NewBaseCharacter.h"
#include "NewCharacter.generated.h"

UCLASS()
class LASTDROPGAME_API ANewCharacter : public ANewBaseCharacter
{
	GENERATED_BODY()

public:

	ANewCharacter();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// COMPONENT
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CPP|Component")
	class UCameraComponent* ThirdPersonCamera;
	UPROPERTY(EditInstanceOnly, Category = "CPP|Component")
	class USpringArmComponent* CameraBoom;
	UPROPERTY(BlueprintReadOnly, Category = "CPP|Component")
	UCapsuleComponent* Capsule;
	UPROPERTY()
	UQyCharacterInputComponent*	QyCharacterInputComponent;
};
