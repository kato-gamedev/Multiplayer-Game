// Fill out your copyright notice in the Description page of Project Settings.


#include "Ability_SetActionChainState.h"

#include "Character/QyCharacterBase.h"
#include "GameplayEffectComponents/TargetTagsGameplayEffectComponent.h"
#include "GlobalHeader/QyGameplayTag.h"
#include "GlobalHeader/QyMacro.h"

UAbility_SetActionChainState::UAbility_SetActionChainState()
{
	// Too lazy to wrote the rest, just use default
	// ReplicationPolicy = EGameplayAbilityReplicationPolicy::ReplicateNo;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerExecution;

	// Change the ability tag here because putting it on PreActivate wouldn't work, i don't really know why, i mean i could try to find out but i'm too lazy.
	// Beside, PreActivate should only be use for dynamic runtime changes, ability tag should be static anyway.
	AbilityTags = FGameplayTagContainer(TAG_State_ActionChain);
}

void UAbility_SetActionChainState::PreActivate(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, FOnGameplayAbilityEnded::FDelegate* OnGameplayAbilityEndedDelegate, const FGameplayEventData* TriggerEventData)
{
	Super::PreActivate(Handle, ActorInfo, ActivationInfo, OnGameplayAbilityEndedDelegate, TriggerEventData);
}

void UAbility_SetActionChainState::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UAbility_SetActionChainState::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,bool bReplicateEndAbility, bool bWasCancelled)
{
	ActivationOwnedTags.Reset();
	
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

