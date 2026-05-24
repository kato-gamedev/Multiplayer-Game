// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "Character/QyCharacterBase.h"
#include "GameFramework/Character.h"
#include "QyEnemy.generated.h"

class UInventoryManager;
class UWidgetComponent;
class UQyAttributeSet_Mana;
class UQyAttributeSet_Stamina;
class UQyAttributeSet_Health;
class UQyAbilitySystemComponent;

UCLASS()
class LASTDROPGAME_API AQyEnemy : public AQyCharacterBase
{
	GENERATED_BODY()
	
public:
	
	AQyEnemy();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};
