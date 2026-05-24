// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

// MY INCLUDE
#include "GlobalHeader/QyEnum.h"
#include "Struct/Inventory/FmInventoryTile.h"
#include "GAS/QyGameplayAbility.h"
#include "Struct/Inventory/QyItem.h"

// MUST INCLUDE
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "QyPlayerController.generated.h"

class UQyAbilitySystemComponent;
class UStorageWidget;
class AQyItem;
// PREDEFINE CLASS
class AQyPlayerState;
class AQyCharacter;
class AQyAbilitySystemComponent;
class UInventoryManager;
class AItemObject;
class UWidget;
class UQyWorldData;
class UGameplayEffect;
class UMainWidget;
class UItemWidget;
class UInputAction;
class UInputMappingContext;

// DELEGATE

UCLASS()
class LASTDROPGAME_API AQyPlayerController : public APlayerController
{
	GENERATED_BODY()
public:
	AQyPlayerController();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void AcknowledgePossession(APawn* P) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
	// VARIABLE
	
	// FOR DEBUGGING
	bool MyAuthority;
	bool MyIsLocalController;

	// IDENTIFY
	UPROPERTY(BlueprintReadOnly)
	EPlayerConnectionType PlayerConnectionType = EPlayerConnectionType::Unidentified;
	
	// NON UPROPERTY VARIABLE
	EExternalState ExternalState = EExternalState::NotSet;
	
	// DEFAULTS ONLY VARIABLE
	
	// Enhanced input
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputMappingContext* GeneralIMC;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputMappingContext* InventoryIMC;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputMappingContext* LoadingScreenIMC;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputAction* LookAction;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputAction* MoveAction;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputAction* RunAction;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputAction* EquipAction;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputAction* InventoryAction;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputAction* SwitchPerspectiveAction;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	TArray<UInputAction*> NineSlotAction;
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Enhanced Input")
	UInputAction* UnequipAction;

	// Inventory
	UPROPERTY(EditDefaultsOnly, Category = "CPP|Widget")
	TSubclassOf<UMainWidget> MainWidgetClass;
	
	// GENERAL UPROPERTY VARIABLE
	
	// Enum
	UPROPERTY(BlueprintReadOnly, Category = "CPP|Enum")
	EInventoryState InventoryState = EInventoryState::Closed;
	UPROPERTY(BlueprintReadOnly, Category = "CPP|Enum")
	EExternalStorageState ExternalStorageState = EExternalStorageState::NoExternalStorage;
	UPROPERTY(BlueprintReadOnly, Category = "CPP|Enum")
	EMappingContextState MappingContextState = EMappingContextState::LoadingScreenMapping;
	
	// Widget
private:
	UPROPERTY()
	UMainWidget* MainWidget;
public:

	// FUNCTION
	
	// Mapping context function
	void UpdateMappingContext() const;
	
	// Input bind function
	
	void SetInventoryVisibility(EInventoryState InInventoryState);
	void ToggleInventoryVisibility();

	// Getter
	UFUNCTION(BlueprintCallable)
	AQyPlayerState* GetQyPlayerState() const;
	UFUNCTION(BlueprintCallable)
	AQyCharacter* GetQyCharacter() const;
	UFUNCTION(BlueprintCallable)
	UQyAbilitySystemComponent* GetQyAbilitySystemComponent();
	UFUNCTION(BlueprintCallable)
	UInventoryManager* GetInventoryManager() const;
	UFUNCTION(BlueprintCallable)
	UMainWidget* GetMainWidget() const;
	
	// Check defaults only variable and print if missing
	void CheckMissingVariable() const;
};
