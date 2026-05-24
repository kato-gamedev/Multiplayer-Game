// Fill out your copyright notice in the Description page of Project Settings.

// MUST INCLUDES
#include "Player/QyPlayerState.h"

// MY INCLUDES
#include "GAS/AttributeSet/QyAttributeSet_Health.h"
#include "GAS/AttributeSet/QyAttributeSet_Stamina.h"
#include "GAS/AttributeSet/QyAttributeSet_Mana.h"
#include "Character/QyCharacter.h"
#include "Player/QyPlayerController.h"
#include "Component/InventoryManager.h"
#include "AbilitySystemComponent.h"
#include "Component/ActionManager.h"
#include "GAS/QyAbilitySystemComponent.h"
#include "Net/UnrealNetwork.h"
#include "GlobalHeader/QyMacro.h"
#include "Widget/MainWidget.h"

AQyPlayerState::AQyPlayerState()
{
	// Set PlayerState's NetUpdateFrequency to the same as the Character
	NetUpdateFrequency = 10.0f;
}

void AQyPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

void AQyPlayerState::BeginPlay()
{
	Super::BeginPlay();

	// For debugging
	CheckMissingVariable();
	MyAuthority = HasAuthority();
}

AQyPlayerController* AQyPlayerState::GetQyPlayerController() const
{
	return Cast<AQyPlayerController>(GetPlayerController());
}

AQyCharacter* AQyPlayerState::GetQyCharacter() const
{
	return GetPawn<AQyCharacter>();
}

void AQyPlayerState::CheckMissingVariable() const
{

}
