// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemPickupActor.h"

#include "ItemObject.h"
#include "Character/QyCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Net/UnrealNetwork.h"


AItemPickupActor::AItemPickupActor()
{
	PrimaryActorTick.bCanEverTick = false;

	bReplicates = true;
	AActor::SetReplicateMovement(true);
	bStaticMeshReplicateMovement = true;
	SetMobility(EComponentMobility::Movable);
}

void AItemPickupActor::BeginPlay()
{
	Super::BeginPlay();

	GetStaticMeshComponent()->SetCollisionObjectType(ItemObjectClass.GetDefaultObject()->CollisionChannel);
	GetStaticMeshComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);
	GetStaticMeshComponent()->SetSimulatePhysics(true);
	GetStaticMeshComponent()->SetNotifyRigidBodyCollision(true);
}

void AItemPickupActor::BeingInteracted(AQyCharacterBase* Interactor)
{
	if (Cast<AQyCharacter>(Interactor))
	{
		// Fix
		//Cast<AQyCharacter>(Interactor)->Server_TryAddAndDestroyItem(this);
	}
}


