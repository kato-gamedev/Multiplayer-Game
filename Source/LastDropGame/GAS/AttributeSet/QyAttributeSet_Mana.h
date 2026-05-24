// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/QyAttributeSet.h"
#include "QyAttributeSet_Mana.generated.h"

UCLASS()
class LASTDROPGAME_API UQyAttributeSet_Mana : public UAttributeSet
{
	GENERATED_BODY()

public:

	// OVERRIDE

	UQyAttributeSet_Mana();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// VARIABLE

	UPROPERTY(ReplicatedUsing = OnRep_Mana, BlueprintReadWrite)
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet_Mana, Mana)

	UPROPERTY(ReplicatedUsing = OnRep_MaxMana, BlueprintReadWrite)
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet_Mana, MaxMana)

	UPROPERTY(ReplicatedUsing = OnRep_ManaRegen, BlueprintReadWrite)
	FGameplayAttributeData ManaRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet_Mana, ManaRegen)

	UFUNCTION()
	virtual void OnRep_Mana(const FGameplayAttributeData& OldMana);
	UFUNCTION()
	virtual void OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana);
	UFUNCTION()
	virtual void OnRep_ManaRegen(const FGameplayAttributeData& OldManaRegen);
};
