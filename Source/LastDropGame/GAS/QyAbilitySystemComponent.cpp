// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/QyAbilitySystemComponent.h"

// MY INCLUDES
#include "AbilityTagRelationship.h"
#include "QyAttributeSet.h"
#include "QyGameplayAbility.h"
#include "Character/QyCharacter.h"
#include "DataAsset/AbilitySet.h"
#include "DataAsset/InitialAttributeValue.h"
#include "GameMode/QyExperience.h"
#include "GameMode/QyWorldSettings.h"
#include "GlobalHeader/QyGameplayTag.h"
#include "GlobalHeader/QyMacro.h"
#include "Logging/StructuredLog.h"
#include "Net/UnrealNetwork.h"

UQyAbilitySystemComponent::UQyAbilitySystemComponent()
{
	QyAttributeSet = CreateDefaultSubobject<UQyAttributeSet>(TEXT("Attribute Set"));
}

void UQyAbilitySystemComponent::BeginPlay()
{
	Super::BeginPlay();
	
	InitAbilityActorInfo(GetQyCharacterBase(), GetQyCharacterBase());
	
	if (GetQyCharacterBase()->HasAuthority())
	{
		SetupInitialAttributeAndAbility();
	}

	if (UQyExperience* Experience = Cast<AQyWorldSettings>(GetWorld()->GetWorldSettings())->GetCurrentExperience().GetDefaultObject())
	{
		InitialAbilitySet = Experience->InitialAbilitySet;
		InitialAttributeValue = Experience->InitialAttributeValue;
		AbilityTagRelationship = Experience->AbilityTagRelationship;
		QyAttributeSet = Experience->QyAttributeSet;
	}
}

void UQyAbilitySystemComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(UQyAbilitySystemComponent, bIsFreeToMove, COND_SkipOwner);
	DOREPLIFETIME_CONDITION(UQyAbilitySystemComponent, bHasMovingInput, COND_SkipOwner);
	DOREPLIFETIME_CONDITION(UQyAbilitySystemComponent, bHasBlockingInput, COND_SkipOwner);
}

void UQyAbilitySystemComponent::LocalTryActivateAbility(FGameplayAbilitySpecHandle AbilityToActivate)
{
	const UQyGameplayAbility* QyAbilityCDO = Cast<UQyGameplayAbility>(FindAbilitySpecFromHandle(AbilityToActivate)->Ability);
	if (!QyAbilityCDO->CanActivateAbility(AbilityToActivate, AbilityActorInfo.Get()))
	{
		if (LocalActionChainState == EActionChainState::CanChain)
		{
			NextAbility = QyAbilityCDO;
			LocalActionChainState = EActionChainState::CanNotChain;
			return;
		}
		return;
	}
	TryActivateAbility(AbilityToActivate);
}

void UQyAbilitySystemComponent::ApplyAbilityBlockAndCancelTags(const FGameplayTagContainer& AbilityTags,UGameplayAbility* RequestingAbility, bool bEnableBlockTags, const FGameplayTagContainer& BlockTags, bool bExecuteCancelTags, const FGameplayTagContainer& CancelTags)
{
	// Use copied version because const reference doesn't allow to append
	FGameplayTagContainer CopiedBlockTags = BlockTags;
	FGameplayTagContainer CopiedCancelTags = CancelTags;
     
	if (AbilityTagRelationship)
	{
		AbilityTagRelationship->GetAbilityTagsToBlockAndCancel(AbilityTags, &CopiedBlockTags, &CopiedCancelTags);
	}
 
	Super::ApplyAbilityBlockAndCancelTags(AbilityTags, RequestingAbility, bEnableBlockTags, CopiedBlockTags, bExecuteCancelTags, CopiedCancelTags);
}

void UQyAbilitySystemComponent::GetRelationshipActivationTagRequirements(const FGameplayTagContainer& AbilityTags,FGameplayTagContainer& OutActivationRequired, FGameplayTagContainer& OutActivationBlocked) const
{
	if (AbilityTagRelationship)
	{
		AbilityTagRelationship->GetActivationRequiredAndBlockedTags(AbilityTags, &OutActivationRequired, &OutActivationBlocked);
	}
}

void UQyAbilitySystemComponent::SetupInitialAttributeAndAbility()
{
	if (!InitialAbilitySet || InitialAbilitySet->AbilitiesToGive.IsEmpty() || !InitialAttributeValue)
	{
		UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: Missing data required to initialize.", GetClass()->GetName(), __LINE__);
		return;
	}

	// Give abilities
	for (TSubclassOf<UQyGameplayAbility> AbilityClass : InitialAbilitySet->AbilitiesToGive)
	{
		GiveAbility(FGameplayAbilitySpec(AbilityClass));
	}

	// Set base attribute values
	for (const TPair<FGameplayAttribute, float>& AttributeBaseValue : InitialAttributeValue->AttributeBaseValues)
	{
		if (HasAttributeSetForAttribute(AttributeBaseValue.Key))
		{
			SetNumericAttributeBase(AttributeBaseValue.Key, AttributeBaseValue.Value);
		}
	}
}

AQyCharacterBase* UQyAbilitySystemComponent::GetQyCharacterBase() const
{
	return Cast<AQyCharacterBase>(GetOwner());
}

AQyCharacter* UQyAbilitySystemComponent::GetQyCharacter() const
{
	return Cast<AQyCharacter>(GetOwner());
}

bool UQyAbilitySystemComponent::GetIfCanNotMoveTagExist() const
{
	return GetOwnedGameplayTags().HasTagExact(TAG_MovementStatus_CanNotMove);
}
