// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AttributeSet/QyAttributeSet_Stamina.h"

#include "Net/UnrealNetwork.h"

UQyAttributeSet_Stamina::UQyAttributeSet_Stamina()
{
	Stamina = 0.f;
	MaxStamina = 0.f;
	StaminaRegen = 0.f;
}

void UQyAttributeSet_Stamina::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet_Stamina, Stamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet_Stamina, MaxStamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet_Stamina, StaminaRegen, COND_None, REPNOTIFY_Always)
}

void UQyAttributeSet_Stamina::OnRep_Stamina(const FGameplayAttributeData& OldStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet_Stamina, Stamina, OldStamina);
}

void UQyAttributeSet_Stamina::OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet_Stamina, MaxStamina, OldMaxStamina);
}

void UQyAttributeSet_Stamina::OnRep_StaminaRegen(const FGameplayAttributeData& OldStaminaRegen)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet_Stamina, StaminaRegen, OldStaminaRegen);
}
