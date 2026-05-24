// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AttributeSet/QyAttributeSet_Mana.h"

#include "Net/UnrealNetwork.h"

UQyAttributeSet_Mana::UQyAttributeSet_Mana()
{
	Mana = 0.f;
	MaxMana = 0.f;
	ManaRegen = 0.f;
}

void UQyAttributeSet_Mana::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet_Mana, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet_Mana, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet_Mana, ManaRegen, COND_None, REPNOTIFY_Always);
}

void UQyAttributeSet_Mana::OnRep_Mana(const FGameplayAttributeData& OldMana)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet_Mana, Mana, OldMana);
}

void UQyAttributeSet_Mana::OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet_Mana, MaxMana, OldMaxMana);
}

void UQyAttributeSet_Mana::OnRep_ManaRegen(const FGameplayAttributeData& OldManaRegen)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet_Mana, ManaRegen, OldManaRegen);
}
