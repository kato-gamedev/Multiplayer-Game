// Fill out your copyright notice in the Description page of Project Settings.


#include "ActionManager.h"

#include "AbilitySystemComponent.h"
#include "Player/QyPlayerController.h"
#include "Player/QyPlayerState.h"
#include "Character/QyCharacter.h"
#include "GAS/QyGameplayAbility.h"
#include "GlobalHeader/QyMacro.h"

UActionManager::UActionManager()
{
	PrimaryComponentTick.bCanEverTick = true;

	GameplayAbilityArray = TArray<TSubclassOf<UGameplayAbility>>();
}

void UActionManager::AddAbilityToStackAndTryActivate(TSubclassOf<UGameplayAbility> InAbility)
{
	// if (!GetAbilitySystemComponent()->FindAbilitySpecFromClass(InAbility))
	// {
	// 	PRINT(Red, "UActionManager: Ability is not granted to the ASC.")
	// }
	//
	// // If busy, don't add to stack
	// if (GetQyCharacterBase()->GetActionChainState() == Busy || GetQyCharacterBase()->GetActionChainState() == Chained)
	// {
	// 	return;
	// }
	//
	// // If there is no other ability in stack, activate the input ability
	// if (GetQyCharacterBase()->GetActionChainState() == Free)
	// {
	// 	if (GameplayAbilityArray.Num() == 1)
	// 	{
	// 		GetAbilitySystemComponent()->OnAbilityEnded.Clear();
	// 		GameplayAbilityArray.RemoveAt(0);
	// 	}
	// 	
	// 	GameplayAbilityArray.Emplace(InAbility);
	// 	GetAbilitySystemComponent()->TryActivateAbilityByClass(InAbility);
	// 	if (!GetAbilitySystemComponent()->OnAbilityEnded.IsBound())
	// 	{
	// 		GetAbilitySystemComponent()->OnAbilityEnded.AddUObject(this, &UActionManager::TryActivateNextAbility);
	// 	}
	// }
	//
	// // If there is 1 ability in stack, add the input ability into stack and wait till the previous ability ended
	// else if (GameplayAbilityArray.Num() == 1)
	// {
	// 	GetQyCharacterBase()->SetActionChainState(Chained, BlockMovement);
	// 	GameplayAbilityArray.Emplace(InAbility);
	// 	if (!GetAbilitySystemComponent()->OnAbilityEnded.IsBound())
	// 	{
	// 		GetAbilitySystemComponent()->OnAbilityEnded.AddUObject(this, &UActionManager::TryActivateNextAbility);
	// 	}
	// }
}

FActiveGameplayEffectHandle UActionManager::ApplyAndAddGameplayEffectToStack(TSubclassOf<UGameplayEffect> InEffect)
{
	const FGameplayEffectContextHandle GameplayEffectContextHandle;
	FActiveGameplayEffectHandle ActiveGameplayEffectHandle = GetAbilitySystemComponent()->ApplyGameplayEffectToSelf(InEffect.GetDefaultObject(), 0.f, GameplayEffectContextHandle);
	GameplayEffectArray.Emplace(ActiveGameplayEffectHandle);
	
	GetAbilitySystemComponent()->OnGameplayEffectRemoved_InfoDelegate(ActiveGameplayEffectHandle)->AddUObject(this, &UActionManager::RemoveGameplayEffectFromStack);
	return ActiveGameplayEffectHandle;
}

void UActionManager::RemoveGameplayEffectFromStack(const FGameplayEffectRemovalInfo& GameplayEffectRemovalInfo)
{
	GameplayEffectArray.Remove(GameplayEffectRemovalInfo.ActiveEffect->Handle);
}

void UActionManager::TryActivateNextAbility(const FAbilityEndedData& AbilityEndedData)
{
	if (GameplayAbilityArray.Num() == 1)
	{
		GetAbilitySystemComponent()->OnAbilityEnded.Clear();
		GameplayAbilityArray.RemoveAt(0);
	}
	if (GameplayAbilityArray.Num() == 2)
	{
		GameplayAbilityArray.RemoveAt(0);
		GetAbilitySystemComponent()->TryActivateAbilityByClass(GameplayAbilityArray[0]);
	}
}

AQyCharacterBase* UActionManager::GetQyCharacterBase() const
{
	if (GetOwner())
	{
		return Cast<AQyCharacterBase>(GetOwner());
	}
	return nullptr;
}

UAbilitySystemComponent* UActionManager::GetAbilitySystemComponent() const
{
	if (GetQyCharacterBase())
	{
		return GetQyCharacterBase()->GetAbilitySystemComponent();
	}
	return nullptr;
}
