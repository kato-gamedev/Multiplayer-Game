// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "QyUserWidget.generated.h"

class UInventoryManager;
class AQyPlayerController;
class AQyCharacter;
class AQyPlayerState;

UCLASS()
class LASTDROPGAME_API UQyUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	// OVERRIDE

	virtual void NativeOnInitialized() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// FUNCTION

	// Custom tick
	UPROPERTY(EditDefaultsOnly, Category = "CPP")
	bool bRunCustomTickRate = false;
	UPROPERTY(EditDefaultsOnly, Category = "CPP")
	float CustomTickRate = 0.f;
	void CallCustomTickAndSetAnotherTimer();
	UFUNCTION(BlueprintImplementableEvent)
	void CustomTick();
	
	// Getter function
	UFUNCTION(BlueprintCallable)
	AQyPlayerController* GetQyPlayerController() const;
	UFUNCTION(BlueprintCallable)
	AQyPlayerState* GetQyPlayerState() const;
	UFUNCTION(BlueprintCallable)
	AQyCharacter* GetQyCharacter() const;
	UFUNCTION(BlueprintCallable)
	UInventoryManager* GetInventoryManager() const;
};
