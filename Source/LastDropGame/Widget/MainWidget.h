// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

// MY INCLUDE
#include "GlobalHeader/QyEnum.h"
#include "GameplayEffectTypes.h"

// MUST INCLUDE
#include "CoreMinimal.h"
#include "Widget/QyUserWidget.h"
#include "MainWidget.generated.h"

struct FGameplayAttribute;
class UQyAbilitySystemComponent;
class UVerticalBox;
class UHorizontalBox;
class UScrollBox;
class UQuickBar;
class UProgressBar;
class UStorageWidget;

UCLASS()
class LASTDROPGAME_API UMainWidget : public UQyUserWidget
{
	GENERATED_BODY()

public:

	UMainWidget();
	virtual void NativeOnInitialized() override;
	// VARIABLE
	
	// FUNCTION

	//- Blueprint event
	//-- Attribute
	void RefreshWidget();
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnCurrentHealthChanged(float CurrentHealth);
	void CurrentHealthAttributeChanged(const FOnAttributeChangeData& Data);
	UFUNCTION(BlueprintImplementableEvent)
	void OnMaxHealthChanged(float MaxHeath);
	void MaxHealthAttributeChanged(const FOnAttributeChangeData& Data);
	UFUNCTION(BlueprintImplementableEvent)
	void OnHealthRegenChanged(float HealthRegen);
	void HealthRegenAttributeChanged(const FOnAttributeChangeData& Data);
	UFUNCTION(BlueprintImplementableEvent)
	void OnCurrentManaChanged(float CurrentMana);
	void CurrentManaAttributeChanged(const FOnAttributeChangeData& Data);
	UFUNCTION(BlueprintImplementableEvent)
	void OnMaxManaChanged(float MaxMana);
	void MaxManaAttributeChanged(const FOnAttributeChangeData& Data);
	UFUNCTION(BlueprintImplementableEvent)
	void OnManaRegenChanged(float ManaRegen);
	void ManaRegenAttributeChanged(const FOnAttributeChangeData& Data);
	UFUNCTION(BlueprintImplementableEvent)
	void OnCurrentStaminaChanged(float CurrentStamina);
	void CurrentStaminaAttributeChanged(const FOnAttributeChangeData& Data);
	UFUNCTION(BlueprintImplementableEvent)
	void OnMaxStaminaChanged(float MaxStamina);
	void MaxStaminaAttributeChanged(const FOnAttributeChangeData& Data);
	UFUNCTION(BlueprintImplementableEvent)
	void OnStaminaRegenChanged(float StaminaRegen);
	void StaminaRegenAttributeChanged(const FOnAttributeChangeData& Data);
	
	//-- Inventory
	UFUNCTION(BlueprintImplementableEvent)
	void OnInventoryVisibilityChanged(EInventoryState CurrentInventoryState);

	// Getter
	AQyCharacter* GetQyCharacter() const;
	UQyAbilitySystemComponent* GetQyAbilitySystemComponent() const;
};
