// Fill out your copyright notice in the Description page of Project Settings.

// MUST INCLUDE
#include "Interactable/Item/ItemEquipActor.h"

// MY INCLUDES
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/KismetMathLibrary.h"

AItemEquipActor::AItemEquipActor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	bReplicates = true;
	bNetUseOwnerRelevancy = true;
	SetMobility(EComponentMobility::Movable);
	
	WeaponCapsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Weapon Capsule"));
	WeaponCapsule->SetupAttachment(GetRootComponent());

}

void AItemEquipActor::BeginPlay()
{
	Super::BeginPlay();

	WeaponCapsule->SetCollisionObjectType(ItemObjectClass.GetDefaultObject()->WeaponHitChannel);
	WeaponCapsule->SetGenerateOverlapEvents(false);
	GetStaticMeshComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AItemEquipActor::FitCapsuleToMesh() const
{
	const FBoxSphereBounds StaticMeshBound = GetStaticMeshComponent()->Bounds;
	WeaponCapsule->SetRelativeLocation(StaticMeshBound.Origin - GetStaticMeshComponent()->GetComponentLocation());
	WeaponCapsule->SetCapsuleSize(FMath::Max(StaticMeshBound.BoxExtent.X, StaticMeshBound.BoxExtent.Y), StaticMeshBound.BoxExtent.Z);
}
