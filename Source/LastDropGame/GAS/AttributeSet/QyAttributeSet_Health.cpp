// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/AttributeSet/QyAttributeSet_Health.h"

#include "Net/UnrealNetwork.h"

UQyAttributeSet_Health::UQyAttributeSet_Health()
{
	Health = 0.f;
    MaxHealth = 0.f;
    HealthRegen = 0.f;
}

void UQyAttributeSet_Health::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet_Health, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet_Health, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UQyAttributeSet_Health, HealthRegen, COND_None, REPNOTIFY_Always);
}

FGameplayAttribute UQyAttributeSet_Health::GetHealthAttribute() const
{
	return FindFieldChecked<FProperty>(UQyAttributeSet_Health::StaticClass(), GET_MEMBER_NAME_CHECKED(UQyAttributeSet_Health, Health));
}

float UQyAttributeSet_Health::GetHealth() const
{
	return Health.GetCurrentValue();
}

void UQyAttributeSet_Health::SetHealth(float InValue)
{
	GetOwningAbilitySystemComponent()->SetNumericAttributeBase(GetHealthAttribute(), InValue);
}

FGameplayAttribute UQyAttributeSet_Health::GetMaxHealthAttribute() const
{
	return FindFieldChecked<FProperty>(UQyAttributeSet_Health::StaticClass(), GET_MEMBER_NAME_CHECKED(UQyAttributeSet_Health, MaxHealth));
}

float UQyAttributeSet_Health::GetMaxHealth() const
{
	return MaxHealth.GetCurrentValue();
}

void UQyAttributeSet_Health::SetMaxHealth(float InValue)
{
	GetOwningAbilitySystemComponent()->SetNumericAttributeBase(GetMaxHealthAttribute(), InValue);
}


void UQyAttributeSet_Health::OnRep_Health(const FGameplayAttributeData& OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet_Health, Health, OldHealth);
	
}

void UQyAttributeSet_Health::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet_Health, MaxHealth, OldMaxHealth);
	
}

void UQyAttributeSet_Health::OnRep_HealthRegen(const FGameplayAttributeData& OldHealthRegen)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UQyAttributeSet_Health, HealthRegen, OldHealthRegen);
}
