// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

// MY INCLUDE
#include "AbilitySystemInterface.h"
#include "InputActionValue.h"
#include "GlobalHeader/QyEnum.h"

// MUST INCLUDE
#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "QyCharacterBase.h"
#include "GameFramework/Character.h"
#include "QyCharacter.generated.h"

class UQyCharacterInputComponent;
class UQyInputConfiguration;
class UInputConfiguration;
class AItemPickupActor;
struct FmStorageData;
class UInputAction;
class AQyStorage;
class UInputMappingContext;
class UFloatingHealthBar;
class UActionManager;
class AQyItem;
class AItemEquipActor;
class UQyAnimInstance;
class UWidgetComponent;
class AQyPlayerController;
class AQyPlayerState;
class UInventoryManager;
class UQyAbilitySystemComponent;
class AItemObject;
class AStaticMeshActor;

// MAIN CLASS
UCLASS()
class LASTDROPGAME_API AQyCharacter : public AQyCharacterBase
{
	GENERATED_BODY()

// public:
//
// 	//// OVERRIDE
//
// 	AQyCharacter();
// 	virtual void BeginPlay() override;
// 	void Timer_TryRefreshMainWidget() const;
// 	
// 	virtual void Tick(float DeltaTime) override;
// 	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
// 	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
// 	virtual void CheckMissingVariable() const override;
// 	
// 	// DEFAULTS ONLY VARIABLE
// 	
// 	// GENERAL UPROPERTY VARIABLE
// 	
// 	//- Component from C++
// 	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "CPP|Component")
// 	class UCameraComponent* ThirdPersonCamera;
// 	UPROPERTY(EditInstanceOnly, Category = "CPP|Component")
// 	class USpringArmComponent* CameraBoom;
// 	UPROPERTY(BlueprintReadOnly, Category = "CPP|Component")
// 	UCapsuleComponent* Capsule;
// 	UPROPERTY()
// 	UQyCharacterInputComponent*	QyCharacterInputComponent;
//
// 	//- Component from BP
// 	UPROPERTY(BlueprintReadWrite, Category = "CPP|Blueprint", meta = (AllowPrivateAccess = "true"))
// 	UCameraComponent* FirstPersonCamera;
// 	
// 	// FUNCTION
//
// 	// Override
// 	virtual void ApplyCurrentPerspective() override;
// 	
// 	//- Input bind function
// 	UPROPERTY()
// 	float YawLimitLookOffset;
// 	UPROPERTY()
// 	float PitchLimitLookOffset;
// 	UPROPERTY()
// 	FRotator CurrentLimitLookRotator;
//
// 	//- Move
// 	
// 	UFUNCTION(Server, Reliable)
// 	void Server_SetRotationToCurrentMovement();
//
// 	//- Pick item
// 	UPROPERTY(EditDefaultsOnly, Category = "CPP|Linetrace")
// 	TEnumAsByte<EObjectTypeQuery> InteractableObjectType;
// 	//-- Just exist to pass in a function
// 	FCollisionObjectQueryParams InteractableObjectTypeStruct;
// 	float LineTraceLength = 1000.f;
// 	float DropItemDistance = 200.f;
// 	UPROPERTY()
// 	AActor* ActorLookingAt;
// 	void Interact();
// 	UFUNCTION(Server, Reliable)
// 	void Server_TryAddAndDestroyItem(AItemPickupActor* ItemEquipActor);
//
// 	//- Drop item
// 	UFUNCTION(Server, Reliable)
// 	void Server_SpawnItem(const AQyItem* ItemToSpawn);
//
// 	//- Checker
// 	bool CanDisplayWidget() const;
// 	
// 	//- Getter
// 	FORCEINLINE UCameraComponent* GetFollowCamera() const { return ThirdPersonCamera; }
// 	
// 	UFUNCTION(BlueprintCallable)
// 	AQyPlayerController* GetQyPlayerController() const;
// 	UFUNCTION(BlueprintCallable)
// 	AQyPlayerState* GetQyPlayerState() const;
};
