// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GlobalHeader/QyEnum.h"

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameplayAbilitySpec.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameFramework/Character.h"
#include "Interactable/InteractableInterface.h"
#include "QyCharacterBase.generated.h"

class UInitialAttributeValue;
class UAbilityTagRelationship;
class AItemObject;
class UInventoryConfiguration;
struct FGameplayAbilitySpecHandle;
class UAbilitySet;
class UQyAbilitySystemComponent;
class UGameplayAbility;
class AQyClothingSlot;
class AQyItem;
class AItemEquipActor;
class AHitManagerActor;
class UQyAnimInstance;
class AQyStorage;
class UInventoryManager;
class UPhysicalAnimationComponent;
class UGameplayEffect;
class UQyGameplayAbility;
class UWidgetComponent;
struct FOnAttributeChangeData;
class UQyAttributeSet;

UCLASS()
class LASTDROPGAME_API AQyCharacterBase : public ACharacter//, public IAbilitySystemInterface, public IInteractableInterface
{
	GENERATED_BODY()

public:
	
	AQyCharacterBase();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;
	virtual void CheckMissingVariable() const;
	
	// COMPONENT
protected:
	UPROPERTY(VisibleDefaultsOnly)
	UQyAbilitySystemComponent* QyAbilitySystemComponent;
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadWrite, meta=(AllowPrivateAccess="true"))
	UInventoryManager* InventoryManager;
	UPROPERTY(VisibleDefaultsOnly)
	UChildActorComponent* HitManager;
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "CPP|Component")
	UWidgetComponent* FloatingHealthBar;
	
	// VARIABLE
	
	UPROPERTY(BlueprintReadOnly, Category="Debug")
	bool MyHasAuthority;
	UPROPERTY(BlueprintReadOnly, Category="Debug")
	bool MyIsLocallyControlled;
	
	//- Interface
	UFUNCTION(BlueprintCallable)
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UFUNCTION(BlueprintCallable)
	UQyAbilitySystemComponent* GetQyAbilitySystemComponent() const;
	
	virtual void BeingInteracted(AQyCharacterBase* Interactor) override;
	
	// Data asset

	//- Inventory
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Data Asset")
	UInventoryConfiguration* InventoryConfiguration = nullptr;
	
	//- Initial perspective
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Perspective")
	EPerspective InitialPerspective;
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "CPP|Enum")
	EPerspective CurrentPerspective = EPerspective::ThirdPerson;
	
	//- Combat system
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CPP|Animation")
	float MontageBlendOut = 0.f;
	
	// Not using now
	EMovingState MovingState = EMovingState::Standing;
	
	UPROPERTY(BlueprintReadWrite, Category = "CPP|GAS")
	EAttackState AttackState = EAttackState::NotAttacking;
	
	// Inventory system
	//- Defaults variable
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Weapon")
	FName WeaponSocketName;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Weapon")
	TSubclassOf<UQyGameplayAbility> EquipGA;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Weapon")
	TSubclassOf<UQyGameplayAbility> UnequipGA;
	
	//- Replicated variable
	UPROPERTY(ReplicatedUsing=OnRep_EquippingItem, BlueprintReadOnly, Category = "CPP|Weapon")
	AQyItem* EquippingItem;
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "CPP|Weapon")
	AItemEquipActor* EquippingItemActor;

	// Clothing
	TArray<AQyClothingSlot*> ClothingSlots;
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "CPP|Clothing")
	AItemEquipActor* HelmetActor;
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "CPP|Clothing")
	AItemEquipActor* ArmorActor;
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "CPP|Clothing")
	AItemEquipActor* PantActor;
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "CPP|Clothing")
	AItemEquipActor* BootActor;

	
	//- Run parallel on client and server
	UPROPERTY()
	AQyItem* RequestedToEquipItem = nullptr;
	//- This boolean is to avoid double clicking on same item to swap.
	//- Normally ActionChainState could handle this, but there will be edge case where the property replication
	//- go down slower than ActionChainState.
	UPROPERTY(BlueprintReadWrite)
	bool CanEquipNewItem = true;
	
	// FUNCTION

	//- Perspective
	void SwitchPerspective();
	// Currently called in attack GAs to set UseYawRotation back to current perspective
	UFUNCTION()
	virtual void ApplyCurrentPerspective();
	UFUNCTION(Server, Reliable)
	void Server_UpdatePerspective(EPerspective InPerspective);
	
	// Rep notify
	UFUNCTION()
	void OnRep_EquippingItem();
	
	//- Inventory system
	void B1_EquipSlot(int SlotIndex);
	UFUNCTION(Server, Reliable)
	void Server_TryEquipItem(AQyItem* InItem);
	UFUNCTION(BlueprintCallable)
	void SpawnItemOnServer();
	
	void B1_UnequipCurrentItem();
	UFUNCTION(Server, Reliable)
	void Server_TryUnequipItem();
	UFUNCTION(BlueprintCallable)
	void UnequipCurrentItem();

	UFUNCTION(Server, Reliable)
	void Server_AddAndInstantEquipItem(TSubclassOf<AItemObject> InItemClass);
	
	// GAS
	/*
	void RefreshFloatingHealthBar(const FOnAttributeChangeData& Data) const;
	UFUNCTION(BlueprintCallable)
	bool IsAlive() const;
	void CheckDeath(const FOnAttributeChangeData& HealthData) const;
	*/
	//- Getter
	UFUNCTION(BlueprintCallable)
	UQyAnimInstance* GetQyAnimInstance() const;
	UFUNCTION(BlueprintCallable)
	UInventoryManager* GetInventoryManager() const;
	UFUNCTION(BlueprintCallable)
	AHitManagerActor* GetHitManagerActor() const;
};
