// Fill out your copyright noticein the Description page of Project Settings.


#include "Widget/QyUserWidget.h"

// MY INCLUDE
#include "Character/QyCharacter.h"
#include "Player/QyPlayerController.h"
#include "Player/QyPlayerState.h"
#include "Component/InventoryManager.h"
#include "GlobalHeader/QyMacro.h"
#include "Logging/StructuredLog.h"

void UQyUserWidget::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

void UQyUserWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	if (bRunCustomTickRate)
	{
		CallCustomTickAndSetAnotherTimer();
	}
}

void UQyUserWidget::CallCustomTickAndSetAnotherTimer()
{
	if (CustomTickRate <= 0)
	{
		UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: CustomTickRate <= 0", GetClass()->GetName(), __LINE__);
		return;
	}
	
	CustomTick();
	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UQyUserWidget::CallCustomTickAndSetAnotherTimer, CustomTickRate);
}

AQyPlayerController* UQyUserWidget::GetQyPlayerController() const
{
	if (GetOwningPlayer())
		return GetOwningPlayer<AQyPlayerController>();
	return nullptr;
}

AQyPlayerState* UQyUserWidget::GetQyPlayerState() const
{
	if (GetOwningPlayer())
		return GetOwningPlayer<AQyPlayerController>()->GetPlayerState<AQyPlayerState>();
	return nullptr;
}

AQyCharacter* UQyUserWidget::GetQyCharacter() const
{
	if (GetOwningPlayer())
		return GetOwningPlayer<AQyPlayerController>()->GetPawn<AQyCharacter>();
	return nullptr;
}

UInventoryManager* UQyUserWidget::GetInventoryManager() const
{
	if (GetQyCharacter())
		return GetQyCharacter()->GetInventoryManager();
	return nullptr;
}