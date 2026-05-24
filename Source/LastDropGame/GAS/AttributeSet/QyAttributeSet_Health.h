// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/QyAttributeSet.h"
#include "QyAttributeSet_Health.generated.h"

UCLASS()
class LASTDROPGAME_API UQyAttributeSet_Health : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	// OVERRIDE

	UQyAttributeSet_Health();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// VARIABLE

	UPROPERTY(ReplicatedUsing = OnRep_Health, BlueprintReadWrite)
	FGameplayAttributeData Health;

	UPROPERTY(ReplicatedUsing = OnRep_MaxHealth, BlueprintReadWrite)
	FGameplayAttributeData MaxHealth;
	
	UPROPERTY(ReplicatedUsing = OnRep_HealthRegen, BlueprintReadWrite)
	FGameplayAttributeData HealthRegen;
	ATTRIBUTE_ACCESSORS(UQyAttributeSet_Health, HealthRegen)
	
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
	
};
