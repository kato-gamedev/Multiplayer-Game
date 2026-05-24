// Fill out your copyright notice in the Description page of Project Settings.

// MUST INCLUDE
#include "Player/QyPlayerController.h"

// MY INCLUDE
#include "GlobalHeader/QyMacro.h"
#include "Character/QyCharacter.h"
#include "EnhancedInputSubsystems.h"
#include "Player/QyPlayerState.h"
#include "Component/InventoryManager.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Widget/MainWidget.h"
#include "GAS/QyAbilitySystemComponent.h"

AQyPlayerController::AQyPlayerController()
{
}

void AQyPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

// PlayerController, PlayerCharacter (and maybe PlayerState, 70% sure) available on server
void AQyPlayerController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);
	
	PlayerConnectionType = IsLocalController() ? EPlayerConnectionType::ServerPlayer : EPlayerConnectionType::ClientPlayer;
}

// Called 2 time on 2 players game, so i guess it will call on local players, server included
void AQyPlayerController::AcknowledgePossession(APawn* P)
{
	Super::AcknowledgePossession(P);
	// DEBUGGING
	MyAuthority = HasAuthority();
	MyIsLocalController = IsLocalController();
	
	// LOCAL PLAYER
	if (MainWidgetClass)
	{
		// Create the main widget
		MainWidget = CreateWidget<UMainWidget>(this, MainWidgetClass);
		MainWidget->AddToViewport();
	}
}

void AQyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	// DEBUGGING
	CheckMissingVariable();
	MyAuthority = HasAuthority();
	MyIsLocalController = IsLocalController();

	if (IsLocalController())
	{
		// INVENTORY
		// Set focus of mouse
		UWidgetBlueprintLibrary::SetInputMode_GameOnly(Cast<APlayerController>(this));
		MappingContextState = EMappingContextState::GeneralMapping;
		UpdateMappingContext();
	}
}

void AQyPlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AQyPlayerController::UpdateMappingContext() const
{
	if (GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			switch (MappingContextState)
			{
			case EMappingContextState::LoadingScreenMapping:
				Subsystem->ClearAllMappings();
				Subsystem->AddMappingContext(LoadingScreenIMC, 0);
				return;
			case EMappingContextState::GeneralMapping:
				Subsystem->ClearAllMappings();
				Subsystem->AddMappingContext(GeneralIMC, 0);
				return;
			case EMappingContextState::InventoryMapping:
				Subsystem->ClearAllMappings();
				Subsystem->AddMappingContext(InventoryIMC, 0);
				return;
			default:
				return;
			}
		}
	}
}

void AQyPlayerController::SetInventoryVisibility(EInventoryState InInventoryState)
{
	if (!IsLocalController())
		return;

	if (InventoryState == InInventoryState)
		return;
	
	InventoryState = InInventoryState;
	if (InventoryState == EInventoryState::Closed)
	{
		// Set mouse cursor
		bShowMouseCursor = false;
		// Set mapping context
		MappingContextState = EMappingContextState::GeneralMapping;
		UpdateMappingContext();
		// Set focus of mouse
		UWidgetBlueprintLibrary::SetInputMode_GameOnly(this);

		if (ExternalStorageState == EExternalStorageState::HaveExternalStorage)
		{
			GetInventoryManager()->OnRemoveAllExternalStorageDelegate.Broadcast();
			GetInventoryManager()->Server_ClearExternalStorage();
			ExternalStorageState = EExternalStorageState::NoExternalStorage;
		}
	}
	else if (InventoryState == EInventoryState::Open)
	{
		// Set mouse cursor
		bShowMouseCursor = true;
		// Set mapping context
		MappingContextState = EMappingContextState::InventoryMapping;
		UpdateMappingContext();
		// Set focus of mouse
		UWidgetBlueprintLibrary::SetInputMode_GameAndUIEx(this, nullptr, EMouseLockMode::LockAlways);
	}

	// Send event to blueprint to adjust visibility
	MainWidget->OnInventoryVisibilityChanged(InventoryState);
}

void AQyPlayerController::ToggleInventoryVisibility()
{
	if (InventoryState == EInventoryState::Closed)
	{
		SetInventoryVisibility(EInventoryState::Open);
	}
	else
	{
		SetInventoryVisibility(EInventoryState::Closed);
	}
}

void AQyPlayerController::CheckMissingVariable() const
{
	if (!LoadingScreenIMC
		|| !GeneralIMC
		|| !InventoryIMC
		|| !LookAction
		|| !MoveAction
		|| !RunAction
		|| !EquipAction
		|| !InventoryAction
		|| !SwitchPerspectiveAction
		|| NineSlotAction.Num() == 0
		|| !UnequipAction
		)
	{
		PRINT(Red, "AQyPlayerController: Missing Enhanced Input stuff.")
	}

	if (MainWidgetClass == nullptr)
	{
		PRINT(Red, "AQyPlayerController: Missing MainWidgetClass.")
	}
}

AQyPlayerState* AQyPlayerController::GetQyPlayerState() const
{
	return GetPlayerState<AQyPlayerState>();
}

AQyCharacter* AQyPlayerController::GetQyCharacter() const
{
	return Cast<AQyCharacter>(GetPawn());
}

UQyAbilitySystemComponent* AQyPlayerController::GetQyAbilitySystemComponent()
{
	if (GetQyCharacter())
	{
		return GetQyCharacter()->GetQyAbilitySystemComponent();
	}
	return nullptr;
}

UInventoryManager* AQyPlayerController::GetInventoryManager() const
{
	if (GetQyCharacter())
	{
		return GetQyCharacter()->GetInventoryManager();
	}
	return nullptr;
}

UMainWidget* AQyPlayerController::GetMainWidget() const
{
	return MainWidget;
}
