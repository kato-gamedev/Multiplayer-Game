// Copyright Nguyen Van Khiet - All Rights Reserved.


#include "NewBaseCharacter.h"

#include "Components/GameFrameworkComponentManager.h"

ANewBaseCharacter::ANewBaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ANewBaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	MyHasAuthority = HasAuthority();
	MyIsLocallyControlled = IsLocallyControlled();
	
	UGameFrameworkComponentManager::AddGameFrameworkComponentReceiver(this);
}

void ANewBaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
