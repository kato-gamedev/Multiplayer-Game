// Fill out your copyright notice in the Description page of Project Settings.

#include "Chest.h"

#include "Character/QyCharacter.h"
#include "Player/QyPlayerController.h"
#include "Component/InventoryManager.h"
#include "Component/StorageManager.h"
#include "GlobalHeader/QyMacro.h"


AChest::AChest()
{
	PrimaryActorTick.bCanEverTick = true;

	bReplicates = true;

	StorageManager = CreateDefaultSubobject<UStorageManager>(TEXT("StorageManager"));
}

void AChest::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
}

void AChest::BeginPlay()
{
	Super::BeginPlay();
}

void AChest::BeingInteracted(AQyCharacterBase* Interactor)
{
	if (const AQyCharacter* QyCharacter = Cast<AQyCharacter>(Interactor))
	{
		// if (QyCharacter->GetQyPlayerController()->ExternalStorageState != EExternalStorageState::HaveExternalStorage)
		//{
			// Fix
			// QyCharacter->GetInventoryManager()->Server_TryOpenStorage(StorageManager->Storage);
		//}
	}
}

UStorageManager* AChest::GetStorageManager() const
{
	return StorageManager;
}

