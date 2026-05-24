// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

// MUST INCLUDE
#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "Abilities/GameplayAbility.h"
#include "GlobalHeader/QyEnum.h"
#include "QyGameplayAbility.generated.h"

class UQyAbilitySystemComponent;
class AQyCharacterBase;
class AQyPlayerController;
enum class EActionChainState : uint8;
class AQyCharacter;
class AQyPlayerState;
class UQyAnimInstance;

// DELEGATES

UENUM()
enum class EAllowMovementPolicy : uint8
{
	NotAllowMovement,
	AllowMovement
};

UCLASS()
class LASTDROPGAME_API UQyGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	// OVERRIDE
	UQyGameplayAbility();
	virtual bool DoesAbilitySatisfyTagRequirements(const UAbilitySystemComponent& AbilitySystemComponent, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const override;
	virtual void PreActivate(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, FOnGameplayAbilityEnded::FDelegate* OnGameplayAbilityEndedDelegate, const FGameplayEventData* TriggerEventData) override;
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	
	UPROPERTY(EditDefaultsOnly, Category = "CPP")
	EAllowMovementPolicy AddCanNotMoveTagPolicy = EAllowMovementPolicy::NotAllowMovement;

	// Blueprint getter and setter
	UFUNCTION(BlueprintCallable)
	AQyCharacterBase* GetQyCharacterBase() const;
	UFUNCTION(BlueprintCallable)
	UQyAnimInstance* GetQyAnimInstance() const;
	UFUNCTION(BlueprintCallable)
	UQyAbilitySystemComponent* GetQyAbilitySystemComponent() const;
	
	// C++ getter and setter
	static AQyCharacterBase* GetQyCharacterBaseFromActorInfo(const FGameplayAbilityActorInfo& ActorInfo);
	static UQyAnimInstance* GetQyAnimInstanceFromActorInfo(const FGameplayAbilityActorInfo& ActorInfo);
	static UAbilitySystemComponent* GetAbilitySystemComponentFromActorInfo(const FGameplayAbilityActorInfo& ActorInfo);

	// COPY FROM NARXIM
	
	// Tells an ability to activate immediately when it's granted. (Useful for passive abilities and abilities forced on others)
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "CPP")
	bool ActivateAbilityOnGranted = false;

	// Which Input Action to bind the activation event to.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "CPP")
	UInputAction* ActivationInputAction = nullptr;

	// What Input Action trigger type to listen to for input pressed events.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "CPP")
	ETriggerEvent InputPressedTriggerType = ETriggerEvent::Started;

	// What Input Action trigger type to listen to for input released events.
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "CPP")
	ETriggerEvent InputReleasedTriggerType = ETriggerEvent::Completed;

protected:
	
	// Think of this as "BeginPlay".
	// Add logic here that should run when the Ability is first initialized.
	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;

	// Called to bind Input Pressed and Input Released events to the Avatar Actor's Enhanced Input Component if it is reachable. 
	void SetupEnhancedInputBindings(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec);

	// Called when the "Activation Input Action" is triggered.
	void HandleInputPressedEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpecHandle SpecHandle);

	// Called when the "Activation Input Action" is completed.
	void HandleInputReleasedEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpecHandle SpecHandle);

	// Override "OnRemoveAbility" to clean up Enhanced Input Bindings.
	virtual void OnRemoveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
};