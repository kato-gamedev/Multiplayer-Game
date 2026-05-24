// Fill out your copyright notice in the Description page of Project Settings.

#include "GAS/QyGameplayAbility.h"

// MY INCLUDE
#include "AbilitySystemGlobals.h"
#include "Character/QyCharacter.h"
#include "GAS/QyAbilitySystemComponent.h"
#include "GlobalHeader/QyGameplayTag.h"

UQyGameplayAbility::UQyGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

// Straight copy from Kaos
bool UQyGameplayAbility::DoesAbilitySatisfyTagRequirements(const UAbilitySystemComponent& AbilitySystemComponent, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
    bool bBlocked = false;
    bool bMissing = false;
 
    const UAbilitySystemGlobals& AbilitySystemGlobals = UAbilitySystemGlobals::Get();
    const FGameplayTag& BlockedTag = AbilitySystemGlobals.ActivateFailTagsBlockedTag;
    const FGameplayTag& MissingTag = AbilitySystemGlobals.ActivateFailTagsMissingTag;
 
    // Check if any of this ability's tags are currently blocked
    if (AbilitySystemComponent.AreAbilityTagsBlocked(AbilityTags))
    {
        bBlocked = true;
    }
 
    /*
     * Relationship related code
     */
     
    const UQyAbilitySystemComponent* KaosASC = Cast<UQyAbilitySystemComponent>(&AbilitySystemComponent);
    static FGameplayTagContainer AbilityRequiredTags;
    AbilityRequiredTags = ActivationRequiredTags;
     
    static FGameplayTagContainer AbilityBlockedTags; 
    AbilityBlockedTags = ActivationBlockedTags;
 
    // This gets the additional tags from the ASC's relationship mapping for the abilities tags.
    if (KaosASC)
    {
        KaosASC->GetRelationshipActivationTagRequirements(AbilityTags, AbilityRequiredTags, AbilityBlockedTags);
    }
 
    /*
     * End of relationship code
     */
 
    // Check to see the required/blocked tags for this ability
    if (AbilityBlockedTags.Num() || AbilityRequiredTags.Num())
    {
        static FGameplayTagContainer AbilitySystemComponentTags;
         
        AbilitySystemComponentTags.Reset();
        AbilitySystemComponent.GetOwnedGameplayTags(AbilitySystemComponentTags);
 
        if (AbilitySystemComponentTags.HasAny(AbilityBlockedTags))
        {
            bBlocked = true;
        }
 
        if (!AbilitySystemComponentTags.HasAll(AbilityRequiredTags))
        {
            bMissing = true;
        }
    }
 
    if (SourceTags != nullptr)
    {
        if (SourceBlockedTags.Num() || SourceRequiredTags.Num())
        {
            if (SourceTags->HasAny(SourceBlockedTags))
            {
                bBlocked = true;
            }
 
            if (!SourceTags->HasAll(SourceRequiredTags))
            {
                bMissing = true;
            }
        }
    }
 
    if (TargetTags != nullptr)
    {
        if (TargetBlockedTags.Num() || TargetRequiredTags.Num())
        {
            if (TargetTags->HasAny(TargetBlockedTags))
            {
                bBlocked = true;
            }
 
            if (!TargetTags->HasAll(TargetRequiredTags))
            {
                bMissing = true;
            }
        }
    }
 
    if (bBlocked)
    {
        if (OptionalRelevantTags && BlockedTag.IsValid())
        {
            OptionalRelevantTags->AddTag(BlockedTag);
        }
        return false;
    }
    if (bMissing)
    {
        if (OptionalRelevantTags && MissingTag.IsValid())
        {
            OptionalRelevantTags->AddTag(MissingTag);
        }
        return false;
    }
 
    return true;
}

void UQyGameplayAbility::PreActivate(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, FOnGameplayAbilityEnded::FDelegate* OnGameplayAbilityEndedDelegate, const FGameplayEventData* TriggerEventData)
{
    if (AddCanNotMoveTagPolicy == EAllowMovementPolicy::NotAllowMovement)
    {
        ActivationOwnedTags.AddTag(TAG_MovementStatus_CanNotMove);
    }
    else
    {
        ActivationOwnedTags.RemoveTag(TAG_MovementStatus_CanNotMove);
    }
    
    Super::PreActivate(Handle, ActorInfo, ActivationInfo, OnGameplayAbilityEndedDelegate, TriggerEventData);
}

void UQyGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    if (AddCanNotMoveTagPolicy == EAllowMovementPolicy::NotAllowMovement)
    {
        // On client, let the client authorize the set of bIsFreeToMove, because this variable is only responsible
        // for animation displaying. If the client is cheating, the animation would only display wrong on their machine
        if (!HasAuthority(&ActivationInfo))
        {
            GetQyAbilitySystemComponent()->bIsFreeToMove = false;
        }
        // On the server, set bIsFreeToMove to the actual state of CanNotMove gameplay tag. If the client is cheating,
        // this would prevent wrong variable getting replicated down to other players
        else
        {
            GetQyAbilitySystemComponent()->bIsFreeToMove = !GetQyAbilitySystemComponent()->GetIfCanNotMoveTagExist();
        }
    }
}

void UQyGameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

    if (AddCanNotMoveTagPolicy == EAllowMovementPolicy::NotAllowMovement)
    {
        // On client, let the client authorize the set of bIsFreeToMove, because this variable is only responsible
        // for animation displaying. If the client is cheating, the animation would only display wrong on their machine
        if (!HasAuthority(&ActivationInfo))
        {
            GetQyAbilitySystemComponent()->bIsFreeToMove = true;
        }
        // On the server, set bIsFreeToMove to the actual state of CanNotMove gameplay tag. If the client is cheating,
        // this would prevent wrong variable getting replicated down to other players
        else
        {
            GetQyAbilitySystemComponent()->bIsFreeToMove = !GetQyAbilitySystemComponent()->GetIfCanNotMoveTagExist();
        }
    }
}

AQyCharacterBase* UQyGameplayAbility::GetQyCharacterBase() const
{
	return Cast<AQyCharacterBase>(CurrentActorInfo->OwnerActor);
}

UQyAnimInstance* UQyGameplayAbility::GetQyAnimInstance() const
{
    return GetValid(GetQyCharacterBase())->GetQyAnimInstance();
}

UQyAbilitySystemComponent* UQyGameplayAbility::GetQyAbilitySystemComponent() const
{
    return GetValid(GetQyCharacterBase())->GetQyAbilitySystemComponent();
}

AQyCharacterBase* UQyGameplayAbility::GetQyCharacterBaseFromActorInfo(const FGameplayAbilityActorInfo& ActorInfo)
{
	return Cast<AQyCharacterBase>(ActorInfo.OwnerActor);
}

UQyAnimInstance* UQyGameplayAbility::GetQyAnimInstanceFromActorInfo(const FGameplayAbilityActorInfo& ActorInfo)
{
    return GetValid(GetQyCharacterBaseFromActorInfo(ActorInfo))->GetQyAnimInstance();
}

UAbilitySystemComponent* UQyGameplayAbility::GetAbilitySystemComponentFromActorInfo(const FGameplayAbilityActorInfo& ActorInfo)
{
    return GetValid(GetQyCharacterBaseFromActorInfo(ActorInfo))->GetAbilitySystemComponent();
}

void UQyGameplayAbility::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);

	// Set up Bindings for Enhanced Input.
	SetupEnhancedInputBindings(ActorInfo, Spec);

	// Try to Activate immediately if "Activate Ability On Granted" is true.
	if (ActivateAbilityOnGranted)
	{
		ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
	}
}

void UQyGameplayAbility::SetupEnhancedInputBindings(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	if (IsValid(ActorInfo->AvatarActor.Get()))
	{
		if (const APawn* AvatarPawn = Cast<APawn>(ActorInfo->AvatarActor.Get()))
		{
			if (const AController* PawnController = AvatarPawn->GetController())
			{
				if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PawnController->InputComponent.Get()))
				{
					if (UQyGameplayAbility* AbilityInstance = Cast<UQyGameplayAbility>(Spec.Ability.Get()))
					{
						// Check to see if the "Activation Input Action" is valid.
						if (IsValid(AbilityInstance->ActivationInputAction))
						{
							// If we have a valid "Input Pressed Trigger" type bind the pressed event.
							if (InputPressedTriggerType != ETriggerEvent::None)
							{
								EnhancedInputComponent->BindAction(AbilityInstance->ActivationInputAction, AbilityInstance->InputPressedTriggerType, AbilityInstance, &ThisClass::HandleInputPressedEvent, ActorInfo, Spec.Handle);
							}

							// If we have a valid "Input Released Trigger" type bind the released event.
							if (InputReleasedTriggerType != ETriggerEvent::None)
							{
								EnhancedInputComponent->BindAction(AbilityInstance->ActivationInputAction, AbilityInstance->InputReleasedTriggerType, AbilityInstance, &ThisClass::HandleInputReleasedEvent, ActorInfo, Spec.Handle);
							}
						}
					}
				}
			}
		}
	}
}

void UQyGameplayAbility::HandleInputPressedEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpecHandle SpecHandle)
{
	// Find the Ability Spec based on the passed in information and set a reference.
	if (FGameplayAbilitySpec* Spec = ActorInfo->AbilitySystemComponent->FindAbilitySpecFromHandle(SpecHandle))
	{
		if (UAbilitySystemComponent* AbilitySystemComponent = ActorInfo->AbilitySystemComponent.Get())
		{
			Spec->InputPressed = true;
			
			if (Spec->IsActive())
			{
				if (Spec->Ability.Get()->bReplicateInputDirectly && AbilitySystemComponent->IsOwnerActorAuthoritative() == false)
				{
					AbilitySystemComponent->ServerSetInputPressed(Spec->Ability.Get()->GetCurrentAbilitySpecHandle());
				}

				AbilitySystemComponent->AbilitySpecInputPressed(*Spec);

				// Invoke the InputPressed event. This is not replicated here. If someone is listening, they may replicate the InputPressed event to the server.
				AbilitySystemComponent->InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputPressed, Spec->Handle, Spec->ActivationInfo.GetActivationPredictionKey());
			}
			else
			{
				// Ability is not active, so try to activate it
				AbilitySystemComponent->TryActivateAbility(SpecHandle);
			}
		}
	}
}

void UQyGameplayAbility::HandleInputReleasedEvent(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpecHandle SpecHandle)
{
	// Find the Ability Spec based on the passed in information and set a reference.
	if (FGameplayAbilitySpec* Spec = ActorInfo->AbilitySystemComponent->FindAbilitySpecFromHandle(SpecHandle))
	{
		if (UAbilitySystemComponent* AbilitySystemComponent = ActorInfo->AbilitySystemComponent.Get())
		{
			Spec->InputPressed = false;
			
			if (Spec && Spec->IsActive())
			{
				if (Spec->Ability.Get()->bReplicateInputDirectly && AbilitySystemComponent->IsOwnerActorAuthoritative() == false)
				{
					AbilitySystemComponent->ServerSetInputReleased(SpecHandle);
				}

				AbilitySystemComponent->AbilitySpecInputReleased(*Spec);

				// Invoke the InputReleased event. This is not replicated here. If someone is listening, they may replicate the InputPressed event to the server.
				AbilitySystemComponent->InvokeReplicatedEvent(EAbilityGenericReplicatedEvent::InputReleased, SpecHandle, Spec->ActivationInfo.GetActivationPredictionKey());
			}
		}
	}
}

void UQyGameplayAbility::OnRemoveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	if (IsValid(ActorInfo->AvatarActor.Get()))
	{
		if (const APawn* AvatarPawn = Cast<APawn>(ActorInfo->AvatarActor.Get()))
		{
			if (const AController* PawnController = AvatarPawn->GetController())
			{
				if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PawnController->InputComponent.Get()))
				{
					// We need to clear the bindings from the Enhanced Input Component when the Ability is removed.
					EnhancedInputComponent->ClearBindingsForObject(Spec.Ability.Get());
				}
			}
		}
	}
	
	Super::OnRemoveAbility(ActorInfo, Spec);
}