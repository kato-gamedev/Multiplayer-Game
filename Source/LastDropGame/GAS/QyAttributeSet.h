// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
// This include is for the children
#include "AbilitySystemComponent.h"
#include "QyAttributeSet.generated.h"

// Add a sum macro
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class LASTDROPGAME_API UQyAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	
	// OVERRIDE
	UQyAttributeSet();
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// VARIABLE

	UPROPERTY(ReplicatedUsing = OnRep_Health, BlueprintReadWrite)
	FGameplayAttributeData Health;
	UPROPERTY(ReplicatedUsing = OnRep_MaxHealth, BlueprintReadWrite)
	FGameplayAttributeData MaxHealth;
	UPROPERTY(ReplicatedUsing = OnRep_HealthRegen, BlueprintReadWrite)
	FGameplayAttributeData HealthRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, HealthRegen)

	UPROPERTY(ReplicatedUsing = OnRep_Mana, BlueprintReadWrite)
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, Mana)
	UPROPERTY(ReplicatedUsing = OnRep_MaxMana, BlueprintReadWrite)
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxMana)
	UPROPERTY(ReplicatedUsing = OnRep_ManaRegen, BlueprintReadWrite)
	FGameplayAttributeData ManaRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, ManaRegen)

	UPROPERTY(ReplicatedUsing = OnRep_Stamina, BlueprintReadWrite)
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, Stamina)
	UPROPERTY(ReplicatedUsing = OnRep_MaxStamina, BlueprintReadWrite)
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, MaxStamina)
	UPROPERTY(ReplicatedUsing = OnRep_StaminaRegen, BlueprintReadWrite)
	FGameplayAttributeData StaminaRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet, StaminaRegen)
	
	UFUNCTION(BlueprintCallable)
	FGameplayAttribute GetHealthAttribute() const;
	UFUNCTION(BlueprintCallable)
	float GetHealth() const;
	UFUNCTION(BlueprintCallable)
	void SetHealth (float InValue);
	
	UFUNCTION(BlueprintCallable)
	FGameplayAttribute GetMaxHealthAttribute() const;
	UFUNCTION(BlueprintCallable)
	float GetMaxHealth() const;
	UFUNCTION(BlueprintCallable)
	void SetMaxHealth (float InValue);
	
	UFUNCTION()
	virtual void OnRep_Health(const FGameplayAttributeData& OldHealth);
	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth);
	UFUNCTION()
	virtual void OnRep_HealthRegen(const FGameplayAttributeData& OldHealthRegen);

	UFUNCTION()
	virtual void OnRep_Mana(const FGameplayAttributeData& OldMana);
	UFUNCTION()
	virtual void OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana);
	UFUNCTION()
	virtual void OnRep_ManaRegen(const FGameplayAttributeData& OldManaRegen);
	
	UFUNCTION()
	virtual void OnRep_Stamina(const FGameplayAttributeData& OldStamina);
	UFUNCTION()
	virtual void OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina);
	UFUNCTION()
	virtual void OnRep_StaminaRegen(const FGameplayAttributeData& OldStaminaRegen);
};
