// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StorageComponent.generated.h"


class AQyStorage;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LASTDROPGAME_API UStorageComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	
	UStorageComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// VARIABLE
	UPROPERTY(Replicated, BlueprintReadWrite)
	TArray<AQyStorage*> StorageArray;
};
