// Fill out your copyright notice in the Description page of Project Settings.

// MUST INCLUDE
#include "Widget/MainWidget.h"

#include "Component/ActionManager.h"
#include "GlobalHeader/QyEnum.h"
#include "Character/QyCharacter.h"
#include "GAS/QyAbilitySystemComponent.h"
#include "GAS/QyAttributeSet.h"


UMainWidget::UMainWidget()
{
}

void UMainWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	/*
	GetQyAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetQyCharacter()->QyAttributeSet->GetHealthAttribute()).AddUObject(this, &UMainWidget::CurrentHealthAttributeChanged);
	GetQyAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetQyCharacter()->QyAttributeSet->GetMaxHealthAttribute()).AddUObject(this, &UMainWidget::MaxHealthAttributeChanged);
	GetQyAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetQyCharacter()->QyAttributeSet->GetHealthRegenAttribute()).AddUObject(this, &UMainWidget::HealthRegenAttributeChanged);
	GetQyAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetQyCharacter()->QyAttributeSet->GetManaAttribute()).AddUObject(this, &UMainWidget::CurrentManaAttributeChanged);
	GetQyAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetQyCharacter()->QyAttributeSet->GetMaxManaAttribute()).AddUObject(this, &UMainWidget::MaxManaAttributeChanged);
	GetQyAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetQyCharacter()->QyAttributeSet->GetManaRegenAttribute()).AddUObject(this, &UMainWidget::ManaRegenAttributeChanged);
	GetQyAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetQyCharacter()->QyAttributeSet->GetStaminaAttribute()).AddUObject(this, &UMainWidget::CurrentStaminaAttributeChanged);
	GetQyAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetQyCharacter()->QyAttributeSet->GetMaxStaminaAttribute()).AddUObject(this, &UMainWidget::MaxStaminaAttributeChanged);
	GetQyAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GetQyCharacter()->QyAttributeSet->GetStaminaRegenAttribute()).AddUObject(this, &UMainWidget::StaminaRegenAttributeChanged);
	*/
}

void UMainWidget::RefreshWidget()
{
	/*
	OnCurrentHealthChanged(GetQyCharacter()->QyAttributeSet->GetHealth());
	OnMaxHealthChanged(GetQyCharacter()->QyAttributeSet->GetMaxHealth());
	OnHealthRegenChanged(GetQyCharacter()->QyAttributeSet->GetHealthRegen());
	OnCurrentManaChanged(GetQyCharacter()->QyAttributeSet->GetMana());
	OnMaxManaChanged(GetQyCharacter()->QyAttributeSet->GetMaxMana());
	OnManaRegenChanged(GetQyCharacter()->QyAttributeSet->GetManaRegen());
	OnCurrentStaminaChanged(GetQyCharacter()->QyAttributeSet->GetStamina());
	OnMaxStaminaChanged(GetQyCharacter()->QyAttributeSet->GetMaxStamina());
	OnStaminaRegenChanged(GetQyCharacter()->QyAttributeSet->GetStaminaRegen());
	*/
}

void UMainWidget::CurrentHealthAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnCurrentHealthChanged(Data.NewValue);
}

void UMainWidget::MaxHealthAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnMaxHealthChanged(Data.NewValue);
}

void UMainWidget::HealthRegenAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnHealthRegenChanged(Data.NewValue);
}

void UMainWidget::CurrentManaAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnCurrentManaChanged(Data.NewValue);
}

void UMainWidget::MaxManaAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnMaxManaChanged(Data.NewValue);
}

void UMainWidget::ManaRegenAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnManaRegenChanged(Data.NewValue);
}

void UMainWidget::CurrentStaminaAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnCurrentStaminaChanged(Data.NewValue);
}

void UMainWidget::MaxStaminaAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnMaxStaminaChanged(Data.NewValue);
}

void UMainWidget::StaminaRegenAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnStaminaRegenChanged(Data.NewValue);
}

// Getter

AQyCharacter* UMainWidget::GetQyCharacter() const
{
	return Cast<AQyCharacter>(GetValid(GetOwningPlayerPawn()));
}

UQyAbilitySystemComponent* UMainWidget::GetQyAbilitySystemComponent() const
{
	return GetValid(GetQyCharacter())->GetQyAbilitySystemComponent();
}
