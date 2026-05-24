// Fill out your copyright notice in the Description page of Project Settings.

#include "QyCharacterBase.h"

#include "QyAnimInstance.h"
#include "QyCharacter.h"
#include "Component/InventoryManager.h"
#include "Components/CapsuleComponent.h"
#include "Components/WidgetComponent.h"
#include "GAS/QyAttributeSet.h"
#include "GAS/QyGameplayAbility.h"
#include "Widget/FloatingHealthBar.h"
#include "GlobalHeader/QyMacro.h"
#include "Component/HitManagerActor.h"
#include "GAS/QyAbilitySystemComponent.h"
#include "DataAsset/AbilitySet.h"
#include "Interactable/Item/ItemEquipActor.h"
#include "Logging/StructuredLog.h"
#include "Net/UnrealNetwork.h"
#include "Player/QyPlayerController.h"
#include "Struct/Inventory/QyStorage.h"

// AQyCharacterBase::AQyCharacterBase()
// {
// 	PrimaryActorTick.bCanEverTick = true;
// 	
// 	// Create managers
// 	InventoryManager = CreateDefaultSubobject<UInventoryManager>(TEXT("Inventory Manager"));
// 	HitManager = CreateDefaultSubobject<UChildActorComponent>(TEXT("Hit Manager"));
// 	
// 	QyAbilitySystemComponent = CreateDefaultSubobject<UQyAbilitySystemComponent>(TEXT("Ability System Component"));
// 	QyAbilitySystemComponent->SetIsReplicated(true);
// 	QyAbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
// 	
// 	
// 	FloatingHealthBar = CreateDefaultSubobject<UWidgetComponent>(TEXT("Floating Heath Bar"));
// 	FloatingHealthBar->SetupAttachment(GetCapsuleComponent());
// }
//
// void AQyCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
// {
// 	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
//
// 	DOREPLIFETIME_CONDITION(AQyCharacterBase, CurrentPerspective, COND_SkipOwner);
// 	DOREPLIFETIME(AQyCharacterBase, EquippingItem);
// 	DOREPLIFETIME(AQyCharacterBase, EquippingItemActor);
// 	DOREPLIFETIME(AQyCharacterBase, HelmetActor);
// 	DOREPLIFETIME(AQyCharacterBase, ArmorActor);
// 	DOREPLIFETIME(AQyCharacterBase, PantActor);
// 	DOREPLIFETIME(AQyCharacterBase, BootActor);
// }
//
// void AQyCharacterBase::CheckMissingVariable() const
// {
// 	if (!HitManager->GetChildActorClass())
// 	{
// 		UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: Missing HitManager's child actor class.", GetClass()->GetName(), __LINE__);
// 	}
// 	if (!MontageBlendOut)
// 	{
// 		UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: Missing MontageBlendOut.", GetClass()->GetName(), __LINE__);
// 	}
// 	if (WeaponSocketName == FName())
// 	{
// 		UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: Missing WeaponSocketName.", GetClass()->GetName(), __LINE__);
// 	}
// 	if (!EquipGA)
// 	{
// 		UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: Missing EquipGA.", GetClass()->GetName(), __LINE__);
// 	}
// 	if (!UnequipGA)
// 	{
// 		UE_LOGFMT(QyLog, Warning, "{Class}, {Line}: Missing UnequipGA.", GetClass()->GetName(), __LINE__);
// 	}
// }
//
// void AQyCharacterBase::BeginPlay()
// {
// 	Super::BeginPlay();
// 	CheckMissingVariable();
// 	
// 	MyHasAuthority = HasAuthority();
// 	MyIsLocallyControlled = IsLocallyControlled();
//
// 	/*
// 	// Floating heath bar
// 	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(QyAttributeSet->GetHealthAttribute()).AddUObject(this, &AQyCharacterBase::RefreshFloatingHealthBar);
// 	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(QyAttributeSet->GetMaxHealthAttribute()).AddUObject(this, &AQyCharacterBase::RefreshFloatingHealthBar);
// 	RefreshFloatingHealthBar(FOnAttributeChangeData());
// 	
// 	// Death. Bind last to character won't die on spawn
// 	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(QyAttributeSet->GetHealthAttribute()).AddUObject(this, &AQyCharacterBase::CheckDeath);
// 	*/
// }
//
//
// void AQyCharacterBase::SwitchPerspective()
// {
// 	CurrentPerspective = CurrentPerspective == EPerspective::FirstPerson ? EPerspective::ThirdPerson : EPerspective::FirstPerson;
// 	ApplyCurrentPerspective();
// }
//
// void AQyCharacterBase::ApplyCurrentPerspective()
// {
// 	if (CurrentPerspective == EPerspective::FirstPerson)
// 	{
// 		bUseControllerRotationYaw = true;
// 	}
// 	else if (CurrentPerspective == EPerspective::ThirdPerson)
// 	{
// 		bUseControllerRotationYaw = false;
// 	}
// 	
// 	// Also update on the server
// 	if (!HasAuthority())
// 	{
// 		Server_UpdatePerspective(CurrentPerspective);
// 	}
// }
//
// void AQyCharacterBase::Server_UpdatePerspective_Implementation(EPerspective InPerspective)
// {
// 	CurrentPerspective = InPerspective;
// 	ApplyCurrentPerspective();
// }
//
// void AQyCharacterBase::OnRep_EquippingItem()
// {
// 	CanEquipNewItem = true;
// }
//
// void AQyCharacterBase::B1_EquipSlot(int SlotIndex)
// {
// 	// // This exist because 2 condition below still have an edge case
// 	// // this 2 are more important than other 2
// 	// if (GetActionChainState() != Free || !CanEquipNewItem)
// 	// 	return;
// 	// Return if quick bar doesn't contain item
// 	if (!GetInventoryManager()->QuickBar.Contains(SlotIndex))
// 		return;
// 	// Return if current item is the same with item trying to equip
// 	// However this condition rely on replication, so be careful when use
// 	AQyItem* ItemToRequest = GetInventoryManager()->QuickBar[SlotIndex];
// 	if (EquippingItem == ItemToRequest)
// 		return;
// 	
// 	GetInventoryManager()->OnHighlightQuickBarItemDelegate.Broadcast(SlotIndex);
// 	CanEquipNewItem = false;
//
// 	// Sent the request to the server, and also store the request item so client side GA can run
// 	RequestedToEquipItem = ItemToRequest;
// 	Server_TryEquipItem(RequestedToEquipItem);
// }
//
// void AQyCharacterBase::Server_TryEquipItem_Implementation(AQyItem* InItem)
// {
// 	if (!InItem->Data.bIsInQuickBar)
// 	{
// 		RequestedToEquipItem = nullptr;
// 	    return;
// 	}
// 	if (EquippingItem == InItem)
// 	{
// 		RequestedToEquipItem = nullptr;
// 		return;
// 	}
// 	
// 	RequestedToEquipItem = InItem;
// 	GetQyAbilitySystemComponent()->TryActivateAbilityByClass(EquipGA);
// }
//
// void AQyCharacterBase::SpawnItemOnServer()
// {
// 	if (HasAuthority())
// 	{
// 		// Change data inside old item
// 		if (EquippingItem)
// 		{
// 			EquippingItem->Data.IsBeingEquipped = false;
// 		}
// 		// Equip new item
// 		EquippingItem = RequestedToEquipItem;
// 		RequestedToEquipItem = nullptr;
// 		EquippingItem->Data.IsBeingEquipped = true;
//
// 		// Spawn the actor
// 		EquippingItemActor = GetWorld()->SpawnActorDeferred<AItemEquipActor>(EquippingItem->Data.ItemObject->ItemEquipActorClass, FTransform());
// 		EquippingItemActor->SetOwner(this);
// 		EquippingItemActor->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, WeaponSocketName);
// 		EquippingItemActor->FinishSpawning(FTransform());
//
// 		// Change equip condition variable for server player, client do this in OnRep_EquippingItem
// 		CanEquipNewItem = true;
// 	}
// }
//
// void AQyCharacterBase::B1_UnequipCurrentItem()
// {
// 	if (EquippingItem && EquippingItemActor)
// 	{
// 		if (CanEquipNewItem)
// 		{
// 			GetInventoryManager()->OnHighlightQuickBarItemDelegate.Broadcast(0);
// 			CanEquipNewItem = false;
// 		}
// 		Server_TryUnequipItem_Implementation();
// 	}
// }
//
// void AQyCharacterBase::Server_TryUnequipItem_Implementation()
// {
// 	if (EquippingItem && EquippingItemActor)
// 	{
// 		GetQyAbilitySystemComponent()->TryActivateAbilityByClass(UnequipGA);
// 	}
// }
//
// void AQyCharacterBase::UnequipCurrentItem()
// {
// 	if (HasAuthority())
// 	{
// 		EquippingItem->Data.IsBeingEquipped = false;
// 		EquippingItem = nullptr;
//
// 		EquippingItemActor->Destroy();
// 		EquippingItemActor = nullptr;
//
// 		CanEquipNewItem = true;
// 	}
// }
//
// void AQyCharacterBase::Server_AddAndInstantEquipItem_Implementation(TSubclassOf<AItemObject> InItemClass)
// {
// 	AQyItem* EquippedItem = nullptr;
// 	if (InventoryManager->TryAddItemToBack(InItemClass.GetDefaultObject(), EquippedItem))
// 	{
// 		RequestedToEquipItem = nullptr;
// 		EquippingItem = EquippedItem;
// 		EquippingItem->Data.IsBeingEquipped = true;
//
// 		// Spawn the actor
// 		EquippingItemActor = GetWorld()->SpawnActorDeferred<AItemEquipActor>(EquippingItem->Data.ItemObject->ItemEquipActorClass, FTransform());
// 		EquippingItemActor->SetOwner(this);
// 		EquippingItemActor->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, WeaponSocketName);
// 		EquippingItemActor->FinishSpawning(FTransform());
//
// 		// Change equip condition variable for server player, client do this in OnRep_EquippingItem
// 		CanEquipNewItem = true;
// 	};
// }
//
// /*
// void AQyCharacterBase::RefreshFloatingHealthBar(const FOnAttributeChangeData& Data) const
// {
// 	if (UFloatingHealthBar* MyFloatingHealthBar = Cast<UFloatingHealthBar>(FloatingHealthBar->GetWidget()))
// 	{
// 		MyFloatingHealthBar->OnRefresh(QyAttributeSet->GetHealth(), QyAttributeSet->GetMaxHealth());
// 	}
// }
//
// bool AQyCharacterBase::IsAlive() const
// {
// 	return QyAttributeSet->GetHealth() > 0;
// }
//
//
// void AQyCharacterBase::CheckDeath(const FOnAttributeChangeData& HealthData) const
// {
// 	// if (HealthData.NewValue <= 0)
// 	// {
// 	// 	GetCapsuleComponent()->DestroyComponent();
// 	// 	FloatingHealthBar->DestroyComponent();
// 	// 	InventoryManager->MarkAsExternalStorage();
// 	// 	GetHitManagerActor()->OnCharacterDie();
// 	// }
// }
// */
//
// UAbilitySystemComponent* AQyCharacterBase::GetAbilitySystemComponent() const
// {
// 	return QyAbilitySystemComponent;
// }
//
// UQyAbilitySystemComponent* AQyCharacterBase::GetQyAbilitySystemComponent() const
// {
// 	return QyAbilitySystemComponent;
// }
//
// void AQyCharacterBase::BeingInteracted(AQyCharacterBase* Interactor)
// {
// 	if (const AQyCharacter* QyCharacter = Cast<AQyCharacter>(Interactor))
// 	{
// 		if (QyCharacter->GetQyPlayerController()->ExternalStorageState != EExternalStorageState::HaveExternalStorage)
// 		{
// 			QyCharacter->GetInventoryManager()->Server_TryOpenStorage(InventoryManager->EquipmentStorage);
// 			QyCharacter->GetInventoryManager()->Server_TryOpenStorage(InventoryManager->InventoryStorage);
// 		}
// 	}
// }
//
// UQyAnimInstance* AQyCharacterBase::GetQyAnimInstance() const
// {
// 	if (GetMesh() && GetMesh()->GetAnimInstance())
// 	{
// 		return Cast<UQyAnimInstance>(GetMesh()->GetAnimInstance());
// 	}
// 	return nullptr;
// }
//
// UInventoryManager* AQyCharacterBase::GetInventoryManager() const
// {
// 	return InventoryManager;
// }
//
// AHitManagerActor* AQyCharacterBase::GetHitManagerActor() const
// {
// 	if (HitManager->GetChildActor())
// 	{
// 		return Cast<AHitManagerActor>(HitManager->GetChildActor());
// 	}
// 	return nullptr;
// }
