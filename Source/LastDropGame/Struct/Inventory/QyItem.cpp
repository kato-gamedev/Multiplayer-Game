// Fill out your copyright notice in the Description page of Project Settings.

#include "Struct/Inventory/QyItem.h"

// MY INCLUDE
#include "QyStorage.h"
#include "Character/QyCharacter.h"
#include "Component/InventoryManager.h"
#include "GlobalHeader/QyMacro.h"
#include "Net/UnrealNetwork.h"
#include "Player/QyPlayerController.h"

AQyItem::AQyItem()
{
	bReplicates = true;
	bNetUseOwnerRelevancy = true;
}

void AQyItem::Initialize(AQyStorage* InParentStorage, AItemObject* InItemObject,
	FIntPoint InLocation, FIntPoint InSize, int InQuantity, bool InIsRotated)
{
	Data = FmItemData(GetUniqueID(), InParentStorage, InItemObject, InLocation, InSize, InQuantity, InIsRotated);
}

void AQyItem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AQyItem, Data);
}

void AQyItem::OnRep_Data()
{
	if (IsParentDataAndWorldPlayerReady())
	{
		// If world player is not in opener list, then skip
		if (!Data.ItemTransform.ParentStorage->Data.Openers.Contains(GetWorldPlayer())
			&& !Data.LastOperationStorage->Data.Openers.Contains(GetWorldPlayer()))
		{
			return;
		}

		// Be careful. I don't really know what the fuck this line of code does
		//- Oh, actually HasDisplayingWidget is not replicated
		if (Data.ItemTransform.ParentStorage->HasDisplayingWidget || Data.LastOperationStorage->HasDisplayingWidget)
		{
			RefreshItem(GetWorldPlayer());
			return;
		}
	}
	// Waiting for parent data and parent widget
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &AQyItem::Timer_TryDisplayData, 0.1f, true);
}

void AQyItem::Timer_TryDisplayData()
{
	if (!IsParentDataAndWorldPlayerReady())
	{
		return;
	}

	// If world player is not in opener list, then skip
	if (!Data.ItemTransform.ParentStorage->Data.Openers.Contains(GetWorldPlayer())
		&& !Data.LastOperationStorage->Data.Openers.Contains(GetWorldPlayer()))
	{
		GetWorldTimerManager().ClearAllTimersForObject(this);
		return;
	}

	// Be careful. I dont really know what the fuck this line of code does
	//- Oh, actually HasDisplayingWidget is not replicated
	if (Data.ItemTransform.ParentStorage->HasDisplayingWidget || Data.LastOperationStorage->HasDisplayingWidget)
	{
		GetWorldTimerManager().ClearAllTimersForObject(this);
		RefreshItem(GetWorldPlayer());
	}
}

void AQyItem::RefreshItem(AQyCharacter* QyCharacter)
{
	// Fix
	// if (Data.bIsInQuickBar)
	// {
	// 	QyCharacter->GetInventoryManager()->TryAddItemToQuickBar(this);
	// }
	// if (!Data.bIsInQuickBar)
	// {
	// 	QyCharacter->GetInventoryManager()->TryRemoveItemFromQuickBar(this);
	// }
	// QyCharacter->GetInventoryManager()->OnRefreshItemDelegate.Broadcast(this);
}

bool AQyItem::IsParentDataAndWorldPlayerReady() const
{
	if (!Data.ItemTransform.ParentStorage->IsDataReady() || !Data.LastOperationStorage->IsDataReady())
		return false;

	if (!GetWorldPlayer() || !GetWorldPlayer()->CanDisplayWidget())
		return false;

	return true;
}

AQyCharacter* AQyItem::GetWorldPlayer() const
{
	AQyPlayerController* QyPlayerController = Cast<AQyPlayerController>(GetWorld()->GetFirstPlayerController());
	if (!QyPlayerController)
		return nullptr;
	
	return GetValid(QyPlayerController->GetQyCharacter());
}
