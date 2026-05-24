
#include "QyStruct.h"

#include "Struct/Data/FmStorageData.h"
#include "Struct/Inventory/QyStorage.h"

FItemTransform::FItemTransform()
{
}

FItemTransform::FItemTransform(AQyStorage* InParentStorage, FIntPoint InLocation, FIntPoint InSize, bool InIsRotated)
{
	ParentStorage = InParentStorage;
	Location = InLocation;
	Size = InSize;
	IsRotated = InIsRotated;
}
