// Copyright Nguyen Van Khiet - All Rights Reserved.


#include "StorageComponent.h"

#include "Struct/Inventory/QyStorage.h"

UStorageComponent::UStorageComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UStorageComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner()->HasAuthority())
	{
		for (AQyStorage* Storage : StorageArray)
		{
			Storage = GetWorld()->SpawnActor<AQyStorage>();
			Storage->SetOwner(GetOwner());
		}
	}
}

void UStorageComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}