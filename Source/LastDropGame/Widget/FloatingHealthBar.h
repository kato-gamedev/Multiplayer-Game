// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widget/QyUserWidget.h"
#include "FloatingHealthBar.generated.h"

UCLASS()
class LASTDROPGAME_API UFloatingHealthBar : public UQyUserWidget
{
	GENERATED_BODY()

public:
	
	virtual void NativeOnInitialized() override;
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnRefresh(float CurrentHealth, float MaxHealth);
};
