// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/QyAttributeSet.h"

#include "Net/UnrealNetwork.h"

UQyAttributeSet::UQyAttributeSet()
{
	Health = 0.f;
	MaxHealth = 0.f;
	HealthRegen = 0.f;
	Mana = 0.f;
	MaxMana = 0.f;
	ManaRegen = 0.f;
	Stamina = 0.f;
	MaxStamina = 0.f;
	StaminaRegen = 0.f;
}

void UQyAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet, HealthRegen, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet, ManaRegen, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet, Stamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet, MaxStamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet, StaminaRegen, COND_None, REPNOTIFY_Always)
}

FGameplayAttribute UQyAttributeSet::GetHealthAttribute() const
{
	return FindFieldChecked<FProperty>(UQyAttributeSet::StaticClass(), GET_MEMBER_NAME_CHECKED(UQyAttributeSet, Health));
}

float UQyAttributeSet::GetHealth() const
{
	return Health.GetCurrentValue();
}

void UQyAttributeSet::SetHealth(float InValue)
{
	GetOwningAbilitySystemComponent()->SetNumericAttributeBase(GetHealthAttribute(), InValue);
}

FGameplayAttribute UQyAttributeSet::GetMaxHealthAttribute() const
{
	return FindFieldChecked<FProperty>(UQyAttributeSet::StaticClass(), GET_MEMBER_NAME_CHECKED(UQyAttributeSet, MaxHealth));
}

float UQyAttributeSet::GetMaxHealth() const
{
	return MaxHealth.GetCurrentValue();
}

void UQyAttributeSet::SetMaxHealth(float InValue)
{
	GetOwningAbilitySystemComponent()->SetNumericAttributeBase(GetMaxHealthAttribute(), InValue);
}

void UQyAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet, Health, OldHealth);
}

void UQyAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet, MaxHealth, OldMaxHealth);
}

void UQyAttributeSet::OnRep_HealthRegen(const FGameplayAttributeData& OldHealthRegen)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet, HealthRegen, OldHealthRegen);
}

void UQyAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldMana)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet, ManaRegen, OldMana);
}

void UQyAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet, MaxMana, OldMaxMana);
}

void UQyAttributeSet::OnRep_ManaRegen(const FGameplayAttributeData& OldManaRegen)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet, ManaRegen, OldManaRegen);
}

void UQyAttributeSet::OnRep_Stamina(const FGameplayAttributeData& OldStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet, Stamina, OldStamina);
}

void UQyAttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet, MaxStamina, OldMaxStamina);
}

void UQyAttributeSet::OnRep_StaminaRegen(const FGameplayAttributeData& OldStaminaRegen)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet, StaminaRegen, OldStaminaRegen);
}
