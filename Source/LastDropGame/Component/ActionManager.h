// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Components/ActorComponent.h"
#include "ActionManager.generated.h"

class AQyCharacterBase;
class AQyCharacter;
class AQyPlayerState;
class AQyPlayerController;
enum class EActionChainState : uint8;
class UQyGameplayAbility;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class LASTDROPGAME_API UActionManager : public UActorComponent
{
	GENERATED_BODY()

public:
	
	UActionManager();
	
	// FUNCTION

	// Getter
	UFUNCTION(BlueprintCallable)
	AQyCharacterBase* GetQyCharacterBase() const;
	UFUNCTION(BlueprintCallable)
	UAbilitySystemComponent* GetAbilitySystemComponent() const;
	
	UFUNCTION(BlueprintCallable)
	void AddAbilityToStackAndTryActivate(TSubclassOf<UGameplayAbility> InAbility);
	UFUNCTION(BlueprintCallable)
	FActiveGameplayEffectHandle ApplyAndAddGameplayEffectToStack(TSubclassOf<UGameplayEffect> InEffect);
	void RemoveGameplayEffectFromStack(const FGameplayEffectRemovalInfo& GameplayEffectRemovalInfo);
	
	void TryActivateNextAbility(const FAbilityEndedData& AbilityEndedData);

	UPROPERTY(BlueprintReadOnly)
	TArray<TSubclassOf<UGameplayAbility>> GameplayAbilityArray;
	UPROPERTY(BlueprintReadOnly)
	TArray<FActiveGameplayEffectHandle> GameplayEffectArray;
};
