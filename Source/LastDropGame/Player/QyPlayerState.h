// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

// MY INCLUDE
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "GAS/QyGameplayAbility.h"
#include "GlobalHeader/QyEnum.h"
#include "Interactable/Item/ItemObject.h"

// MUST INCLUDE
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "QyPlayerState.generated.h"

class AQyStorage;
// FORWARD DECLARE
struct FyInventory;
class AQyCharacter;
class AQyPlayerController;
class UQyAttributeSet_Health;
class UQyAttributeSet_Stamina;
class UQyAttributeSet_Mana;
class UGameplayEffect;
class UQyAbilitySystemComponent;
class UInventoryManager;
class UActionManager;

// MAIN CLASS
UCLASS()
class LASTDROPGAME_API AQyPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	// OVERRIDE

	AQyPlayerState();
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// NON UPROPERTY VARIABLE
	
	// GENERAL UPROPERTY VARIABLE

	// FOR DEBUGGING
	bool MyAuthority;
	bool MyIsLocalController;

	// DEFAULTS ONLY VARIABLE
	
	// FUNCTION
	
	// Getter function   
	UFUNCTION(BlueprintCallable)
	AQyPlayerController* GetQyPlayerController() const;
	UFUNCTION(BlueprintCallable)
	AQyCharacter* GetQyCharacter() const;

	void CheckMissingVariable() const;
};
  