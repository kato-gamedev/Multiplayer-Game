// // Fill out your copyright notice in the Description page of Project Settings.
//
//
// #include "UAbilityTask_PlayBothMontageAndWait.h"
//
// #include "Animation/AnimMontage.h"
// #include "GameFramework/Character.h"
// #include "AbilitySystemComponent.h"
// #include "AbilitySystemLog.h"
// #include "AbilitySystemGlobals.h"
//
// static bool GUseAggressivePlayMontageAndWaitEndTask = true;
// static FAutoConsoleVariableRef CVarAggressivePlayMontageAndWaitEndTask(TEXT("AbilitySystem.PlayMontage.AggressiveEndTask"), GUseAggressivePlayMontageAndWaitEndTask, TEXT("This should be set to true in order to avoid multiple callbacks off an AbilityTask_PlayMontageAndWait node"));
//
// void UAbilityTask_PlayBothMontageAndWait::OnMontageBlendingOut(UAnimMontage* Montage, bool bInterrupted)
// {
// 	const bool bPlayingThisMontage = (Montage == FirstMontage) && Ability && (Ability->GetCurrentMontage() == FirstMontage || Ability->GetCurrentMontage() == SecondMontage);
// 	if (bPlayingThisMontage)
// 	{
// 		// Reset AnimRootMotionTranslationScale
// 		ACharacter* Character = Cast<ACharacter>(GetAvatarActor());
// 		if (Character && (Character->GetLocalRole() == ROLE_Authority ||
// 							(Character->GetLocalRole() == ROLE_AutonomousProxy && Ability->GetNetExecutionPolicy() == EGameplayAbilityNetExecutionPolicy::LocalPredicted)))
// 		{
// 			Character->SetAnimRootMotionTranslationScale(1.f);
// 		}
// 	}
//
// 	if (bPlayingThisMontage && (bInterrupted || !bAllowInterruptAfterBlendOut))
// 	{
// 		if (UAbilitySystemComponent* ASC = AbilitySystemComponent.Get())
// 		{
// 			ASC->ClearAnimatingAbility(Ability);
// 		}
// 	}
//
// 	if (ShouldBroadcastAbilityTaskDelegates())
// 	{
// 		if (bInterrupted)
// 		{
// 			OnInterrupted.Broadcast();
//
// 			if (GUseAggressivePlayMontageAndWaitEndTask)
// 			{
// 				EndTask();
// 			}
// 		}
// 		else
// 		{
// 			OnBlendOut.Broadcast();
// 		}
// 	}
// }
//
// void UAbilityTask_PlayBothMontageAndWait::OnMontageInterrupted()
// {
// 	// Call the new function
// 	OnGameplayAbilityCancelled();
// }
//
// void UAbilityTask_PlayBothMontageAndWait::OnGameplayAbilityCancelled()
// {
// 	if (StopPlayingMontage() || bAllowInterruptAfterBlendOut)
// 	{
// 		// Let the BP handle the interrupt as well
// 		if (ShouldBroadcastAbilityTaskDelegates())
// 		{
// 			OnInterrupted.Broadcast();
// 		}
// 	}
//
// 	if (GUseAggressivePlayMontageAndWaitEndTask)
// 	{
// 		EndTask();
// 	}
// }
//
// void UAbilityTask_PlayBothMontageAndWait::OnMontageEnded(UAnimMontage* Montage, bool bInterrupted)
// {
// 	if (!bInterrupted)
// 	{
// 		if (ShouldBroadcastAbilityTaskDelegates())
// 		{
// 			OnCompleted.Broadcast();
// 		}
// 	}
//
// 	EndTask();
// }
//
// UAbilityTask_PlayBothMontageAndWait* UAbilityTask_PlayBothMontageAndWait::CreatePlayBothMontageAndWaitProxy(UGameplayAbility* OwningAbility,
// 	FName TaskInstanceName, UAnimMontage *FirstMontage, UAnimMontage *SecondMontage, float Rate, FName StartSection, bool bStopWhenAbilityEnds, float AnimRootMotionTranslationScale, float StartTimeSeconds, bool bAllowInterruptAfterBlendOut)
// {
//
// 	UAbilitySystemGlobals::NonShipping_ApplyGlobalAbilityScaler_Rate(Rate);
//
// 	UAbilityTask_PlayBothMontageAndWait* MyObj = NewAbilityTask<UAbilityTask_PlayBothMontageAndWait>(OwningAbility, TaskInstanceName);
// 	MyObj->FirstMontage = FirstMontage;
// 	MyObj->SecondMontage = SecondMontage;
// 	MyObj->Rate = Rate;
// 	MyObj->StartSection = StartSection;
// 	MyObj->AnimRootMotionTranslationScale = AnimRootMotionTranslationScale;
// 	MyObj->bStopWhenAbilityEnds = bStopWhenAbilityEnds;
// 	MyObj->bAllowInterruptAfterBlendOut = bAllowInterruptAfterBlendOut;
// 	MyObj->StartTimeSeconds = StartTimeSeconds;
// 	
// 	return MyObj;
// }
//
// void UAbilityTask_PlayBothMontageAndWait::Activate()
// {
// 	if (Ability == nullptr)
// 	{
// 		return;
// 	}
//
// 	bool bPlayedMontage = false;
//
// 	if (UAbilitySystemComponent* ASC = AbilitySystemComponent.Get())
// 	{
// 		const FGameplayAbilityActorInfo* ActorInfo = Ability->GetCurrentActorInfo();
// 		UAnimInstance* AnimInstance = ActorInfo->GetAnimInstance();
// 		if (AnimInstance != nullptr)
// 		{
// 			if (ASC->PlayMontage(Ability, Ability->GetCurrentActivationInfo(), FirstMontage, Rate, StartSection, StartTimeSeconds) > 0.f
// 				&& ASC->PlayMontage(Ability, Ability->GetCurrentActivationInfo(), SecondMontage, Rate, StartSection, StartTimeSeconds) > 0.f)
// 			{
// 				// Playing a montage could potentially fire off a callback into game code which could kill this ability! Early out if we are  pending kill.
// 				if (ShouldBroadcastAbilityTaskDelegates() == false)
// 				{
// 					return;
// 				}
//
// 				InterruptedHandle = Ability->OnGameplayAbilityCancelled.AddUObject(this, &UAbilityTask_PlayBothMontageAndWait::OnGameplayAbilityCancelled);
//
// 				BlendingOutDelegate.BindUObject(this, &UAbilityTask_PlayBothMontageAndWait::OnMontageBlendingOut);
// 				AnimInstance->Montage_SetBlendingOutDelegate(BlendingOutDelegate, FirstMontage);
//
// 				MontageEndedDelegate.BindUObject(this, &UAbilityTask_PlayBothMontageAndWait::OnMontageEnded);
// 				AnimInstance->Montage_SetEndDelegate(MontageEndedDelegate, FirstMontage);
//
// 				ACharacter* Character = Cast<ACharacter>(GetAvatarActor());
// 				if (Character && (Character->GetLocalRole() == ROLE_Authority ||
// 								  (Character->GetLocalRole() == ROLE_AutonomousProxy && Ability->GetNetExecutionPolicy() == EGameplayAbilityNetExecutionPolicy::LocalPredicted)))
// 				{
// 					Character->SetAnimRootMotionTranslationScale(AnimRootMotionTranslationScale);
// 				}
//
// 				bPlayedMontage = true;
// 			}
// 		}
// 		else
// 		{
// 			ABILITY_LOG(Warning, TEXT("UAbilityTask_PlayBothMontageAndWait call to PlayMontage failed!"));
// 		}
// 	}
// 	else
// 	{
// 		ABILITY_LOG(Warning, TEXT("UAbilityTask_PlayBothMontageAndWait called on invalid AbilitySystemComponent"));
// 	}
//
// 	if (!bPlayedMontage)
// 	{
// 		ABILITY_LOG(Warning, TEXT("UAbilityTask_PlayBothMontageAndWait called in Ability %s failed to play montage %s; Task Instance Name %s."), *Ability->GetName(), *GetNameSafe(FirstMontage),*InstanceName.ToString());
// 		if (ShouldBroadcastAbilityTaskDelegates())
// 		{
// 			OnCancelled.Broadcast();
// 		}
// 	}
//
// 	SetWaitingOnAvatar();
// }
//
// void UAbilityTask_PlayBothMontageAndWait::ExternalCancel()
// {
// 	if (ShouldBroadcastAbilityTaskDelegates())
// 	{
// 		OnCancelled.Broadcast();
// 	}
// 	Super::ExternalCancel();
// }
//
// void UAbilityTask_PlayBothMontageAndWait::OnDestroy(bool AbilityEnded)
// {
// 	// Note: Clearing montage end delegate isn't necessary since its not a multicast and will be cleared when the next montage plays.
// 	// (If we are destroyed, it will detect this and not do anything)
//
// 	// This delegate, however, should be cleared as it is a multicast
// 	if (Ability)
// 	{
// 		Ability->OnGameplayAbilityCancelled.Remove(InterruptedHandle);
// 		if (AbilityEnded && bStopWhenAbilityEnds)
// 		{
// 			StopPlayingMontage();
// 		}
// 	}
//
// 	Super::OnDestroy(AbilityEnded);
//
// }
//
// bool UAbilityTask_PlayBothMontageAndWait::StopPlayingMontage()
// {
// 	if (Ability == nullptr)
// 	{
// 		return false;
// 	}
//
// 	const FGameplayAbilityActorInfo* ActorInfo = Ability->GetCurrentActorInfo();
// 	if (ActorInfo == nullptr)
// 	{
// 		return false;
// 	}
//
// 	UAnimInstance* AnimInstance = ActorInfo->GetAnimInstance();
// 	if (AnimInstance == nullptr)
// 	{
// 		return false;
// 	}
//
// 	// Check if the montage is still playing
// 	// The ability would have been interrupted, in which case we should automatically stop the montage
// 	UAbilitySystemComponent* ASC = AbilitySystemComponent.Get();
// 	if (ASC && Ability)
// 	{
// 		if (ASC->GetAnimatingAbility() == Ability
// 			&& (ASC->GetCurrentMontage() == FirstMontage || ASC->GetCurrentMontage() == SecondMontage))
// 		{
// 			// Unbind delegates so they don't get called as well
// 			FAnimMontageInstance* FirstMontageInstance = AnimInstance->GetActiveInstanceForMontage(FirstMontage);
// 			if (FirstMontageInstance)
// 			{
// 				FirstMontageInstance->OnMontageBlendingOutStarted.Unbind();
// 				FirstMontageInstance->OnMontageEnded.Unbind();
// 			}
//
// 			FAnimMontageInstance* SecondMontageInstance = AnimInstance->GetActiveInstanceForMontage(SecondMontage);
// 			if (SecondMontageInstance)
// 			{
// 				SecondMontageInstance->OnMontageBlendingOutStarted.Unbind();
// 				SecondMontageInstance->OnMontageEnded.Unbind();
// 			}
//
// 			ASC->CurrentMontageStop();
// 			return true;
// 		}
// 	}
//
// 	return false;
// }
//
// FString UAbilityTask_PlayBothMontageAndWait::GetDebugString() const
// {
// 	UAnimMontage* PlayingMontage = nullptr;
// 	if (Ability)
// 	{
// 		const FGameplayAbilityActorInfo* ActorInfo = Ability->GetCurrentActorInfo();
// 		UAnimInstance* AnimInstance = ActorInfo->GetAnimInstance();
//
// 		if (AnimInstance != nullptr)
// 		{
// 			PlayingMontage = AnimInstance->Montage_IsActive(FirstMontage) ? ToRawPtr(FirstMontage) : AnimInstance->GetCurrentActiveMontage();
// 		}
// 	}
//
// 	return FString::Printf(TEXT("PlayMontageAndWait. MontageToPlay: %s  (Currently Playing): %s"), *GetNameSafe(FirstMontage), *GetNameSafe(PlayingMontage));
// }
