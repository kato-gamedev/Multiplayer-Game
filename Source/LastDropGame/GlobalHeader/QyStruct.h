#pragma once

#include "QyStruct.generated.h"

class AQyStorage;

USTRUCT(BlueprintType)
struct FItemTransform
{
	GENERATED_BODY()

	FItemTransform();
	FItemTransform(AQyStorage* InParentStorage, FIntPoint InLocation, FIntPoint InSize, bool InIsRotated);

	UPROPERTY(BlueprintReadWrite)
	AQyStorage* ParentStorage = nullptr;
	UPROPERTY(BlueprintReadWrite)
	FIntPoint Location = FIntPoint();
	UPROPERTY(BlueprintReadWrite)
	FIntPoint Size = FIntPoint();
	UPROPERTY(BlueprintReadWrite)
	bool IsRotated = false;

	bool operator==(const FItemTransform&) const = default;
	FItemTransform& operator=(const FItemTransform&) = default;
};