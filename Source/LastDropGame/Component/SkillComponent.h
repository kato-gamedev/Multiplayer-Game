// Copyright Nguyen Van Khiet - All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SkillComponent.generated.h"


class UQyGameplayAbility;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class LASTDROPGAME_API USkillComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	USkillComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	TMap<int, UQyGameplayAbility*> SkillMap;
};
