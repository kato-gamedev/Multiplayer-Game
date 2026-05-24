// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

// MY INCLUDE
#include "GameplayAbilitySpecHandle.h"

// MUST INCLUDE
#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GlobalHeader/QyEnum.h"
#include "QyAbilitySystemComponent.generated.h"

class UAbilitySet;
class UInitialAttributeValue;
class UQyAttributeSet;
class AQyCharacterBase;
class AQyCharacter;
class UAbilityTagRelationship;
class UQyGameplayAbility;

UCLASS()
class LASTDROPGAME_API UQyAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
public:

	UQyAbilitySystemComponent();
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	// Data
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Data Asset")
	UAbilitySet* InitialAbilitySet = nullptr;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Data Asset")
	UInitialAttributeValue* InitialAttributeValue = nullptr;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Data Asset")
	UAbilityTagRelationship* AbilityTagRelationship = nullptr;
	UPROPERTY(BlueprintReadOnly, Category = "CPP|Data Asset")
	UQyAttributeSet* QyAttributeSet = nullptr;
	
	// Straight copy from Lyra. Use to manage Enhanced Input

	// Try to activate ability or stack them till the next free tag
	// Called inside AQyPlayerController::PostProcessInput - a tick function
	void LocalTryActivateAbility(FGameplayAbilitySpecHandle AbilityToActivate);

	// Copy from Kaos. Use to manage AbilityTag relationship

	// For block and cancel tag
	virtual void ApplyAbilityBlockAndCancelTags(const FGameplayTagContainer& AbilityTags, UGameplayAbility* RequestingAbility, bool bEnableBlockTags, const FGameplayTagContainer& BlockTags, bool bExecuteCancelTags, const FGameplayTagContainer& CancelTags) override;
	void GetRelationshipActivationTagRequirements(const FGameplayTagContainer& AbilityTags, FGameplayTagContainer& OutActivationRequired, FGameplayTagContainer& OutActivationBlocked) const;

	//
	void SetupInitialAttributeAndAbility();
	
	// For chaining ability
	EActionChainState LocalActionChainState = EActionChainState::CanNotChain;
	UPROPERTY()
	const UQyGameplayAbility* NextAbility = nullptr;
	
	// Getter
	AQyCharacterBase* GetQyCharacterBase() const;
	AQyCharacter* GetQyCharacter() const;

	// My code
	UPROPERTY(Replicated, BlueprintReadWrite)
	bool bIsFreeToMove = true;
	UPROPERTY(Replicated, BlueprintReadWrite)
	bool bHasMovingInput = false;
	UPROPERTY(Replicated, BlueprintReadWrite)
	bool bHasBlockingInput = false;
	
	UFUNCTION(BlueprintCallable)
	bool GetIfCanNotMoveTagExist() const;
};
