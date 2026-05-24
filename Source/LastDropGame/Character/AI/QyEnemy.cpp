// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/AI/QyEnemy.h"

#include "Component/InventoryManager.h"
#include "Components/CapsuleComponent.h"
#include "GAS/QyAbilitySystemComponent.h"
#include "Components/WidgetComponent.h"

AQyEnemy::AQyEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
}

void AQyEnemy::BeginPlay()
{
	Super::BeginPlay();
	
}

void AQyEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

