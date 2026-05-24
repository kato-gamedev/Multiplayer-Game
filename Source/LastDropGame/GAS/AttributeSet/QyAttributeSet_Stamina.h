// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/QyAttributeSet.h"
#include "QyAttributeSet_Stamina.generated.h"

UCLASS()
class LASTDROPGAME_API UQyAttributeSet_Stamina : public UAttributeSet
{
	GENERATED_BODY()

public:

	// OVERRIDE

	UQyAttributeSet_Stamina();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// VARIABLE

	UPROPERTY(ReplicatedUsing = OnRep_Stamina, BlueprintReadWrite)
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet_Stamina, Stamina)

	UPROPERTY(ReplicatedUsing = OnRep_MaxStamina, BlueprintReadWrite)
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet_Stamina, MaxStamina)

	UPROPERTY(ReplicatedUsing = OnRep_StaminaRegen, BlueprintReadWrite)
	FGameplayAttributeData StaminaRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet_Stamina, StaminaRegen)

	UFUNCTION()
	virtual void OnRep_Stamina(const FGameplayAttributeData& OldStamina);
	UFUNCTION()
	virtual void OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina);
	UFUNCTION()
	virtual void OnRep_StaminaRegen(const FGameplayAttributeData& OldStaminaRegen);
};
