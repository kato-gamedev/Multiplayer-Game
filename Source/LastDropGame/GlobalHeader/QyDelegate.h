#pragma once

#include "QyDelegate.generated.h"

class AQyItem;
class AQyStorage;

UDELEGATE()

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRefreshStorageSignature, AQyStorage*, Storage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRemoveAllExternalStorageSignature);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRefreshItemSignature, AQyItem*, Item);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRefreshQuickBarSignature, TArray<AQyItem*>, QuickBar);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHighlightQuickBarItemSignature, int, SlotIndex);