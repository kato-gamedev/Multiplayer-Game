// Fill out your copyright notice in the Description page of Project Settings.

// MUST INCLUDE
#include "Character/QyCharacter.h"

// EPIC INCLUDE
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"

// MY INCLUDE
#include "GAS/QyAbilitySystemComponent.h"
#include "Player/QyPlayerController.h"
#include "Player/QyPlayerState.h"
#include "Component/InventoryManager.h"
#include "Interactable/Item/ItemObject.h"
#include "Interactable/Item/ItemEquipActor.h"
#include "Widget/MainWidget.h"
#include "GlobalHeader/QyEnum.h"
#include "GlobalHeader/QyMacro.h"

// FROM ENGINE
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "QyCharacterInputComponent.h"
#include "QyPawnData.h"
#include "Struct/Inventory/QyStorage.h"
#include "Tasks/Task.h"
#include "Components/WidgetComponent.h"
#include "GameMode/QyExperience.h"
#include "GameMode/QyWorldSettings.h"
#include "Input/QyInputConfiguration.h"
#include "Interactable/Item/ItemPickupActor.h"

// AQyCharacter::AQyCharacter()
// {
// 	PrimaryActorTick.bCanEverTick = true;
//
// 	// Components
// 	QyCharacterInputComponent = CreateDefaultSubobject<UQyCharacterInputComponent>(TEXT("CharacterInputComponent"));
// 	
// 	// Most of the stuff from here was copied from Third Person project
//
// 	// Set size for collision capsule
// 	Capsule = GetCapsuleComponent();
// 	Capsule->InitCapsuleSize(42.f, 96.0f);
//
// 	// Don't rotate when the controller rotates. Let that just affect the camera.
// 	bUseControllerRotationPitch = false;
// 	bUseControllerRotationYaw = false;
// 	bUseControllerRotationRoll = false;
//
// 	// Configure character movement
// 	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
// 	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate
//
// 	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
// 	// instead of recompiling to adjust them
// 	GetCharacterMovement()->JumpZVelocity = 700.f;
// 	GetCharacterMovement()->AirControl = 0.35f;
// 	GetCharacterMovement()->MaxWalkSpeed = 500.f;
// 	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
// 	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
// 	GetCharacterMovement()->GravityScale = 1.75f;
// 	GetCharacterMovement()->MaxAcceleration = 1500.f;
// 	GetCharacterMovement()->BrakingFrictionFactor = 1.f;
// 	GetCharacterMovement()->bUseSeparateBrakingFriction = true;
// 	GetCharacterMovement()->BrakingFriction = 0.f;
//
// 	// Create a camera boom (pulls in towards the player if there is a collision)
// 	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
// 	CameraBoom->SetupAttachment(RootComponent);
// 	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
// 	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller
//
// 	// Create third person camera
// 	ThirdPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ThirdPersonCamera"));
// 	ThirdPersonCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
// 	ThirdPersonCamera->SetRelativeLocation(FVector(-10.f, 0.f, 60.f)); // Position the camera
// 	ThirdPersonCamera->bUsePawnControlRotation = false; // Camera rotate relative to arm
// 	
// 	//CharacterMovement->bUseControllerDesiredRotation = true;
// 	//CharacterMovement->bOrientRotationToMovement = false;
// }
//
// void AQyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
// {
// 	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
// }
//
// void AQyCharacter::CheckMissingVariable() const
// {
// 	Super::CheckMissingVariable();
// 	
// 	if (!InteractableObjectType)
// 	{
// 		PRINT(Red, "AQyCharacter: Missing InteractableObjectType.")
// 	}
// }
//
// void AQyCharacter::BeginPlay()
// {
// 	Super::BeginPlay();
// 	
// 	// Setup initial perspective
// 	CurrentPerspective = InitialPerspective;
// 	ApplyCurrentPerspective();
//
// 	// SETUP UI
// 	if (IsLocallyControlled())
// 	{
// 		FloatingHealthBar->SetVisibility(false);
// 		FTimerHandle TimerHandle;
// 		GetWorldTimerManager().SetTimer(TimerHandle, this, &AQyCharacter::Timer_TryRefreshMainWidget, 0.1f, true);
// 	}
// 	
// 	// LINE TRACE
// 	// Initialize the struct for line trace with ItemObjectType
// 	// Must pass in an array, because if pass single argument, it will convert any int to TraceChannel
// 	TArray<TEnumAsByte<EObjectTypeQuery>> EnumArray = TArray<TEnumAsByte<EObjectTypeQuery>>();
// 	EnumArray.Emplace(InteractableObjectType);
// 	InteractableObjectTypeStruct = FCollisionObjectQueryParams(EnumArray);
// }
//
// void AQyCharacter::Timer_TryRefreshMainWidget() const
// {
// 	if (GetQyPlayerController()) if (GetQyPlayerController()->GetMainWidget())
// 	{
// 		GetQyPlayerController()->GetMainWidget()->RefreshWidget();
// 		GetWorldTimerManager().ClearAllTimersForObject(this);
// 	}
// }
//
// void AQyCharacter::Tick(float DeltaTime)
// {
// 	Super::Tick(DeltaTime);
//
// 	// Line trace for the item
// 	if (IsLocallyControlled())
// 	{
// 		FHitResult HitResult;
// 		if (
// 			GetWorld()->SweepSingleByObjectType(HitResult, ThirdPersonCamera->GetComponentLocation(),
// 			ThirdPersonCamera->GetComponentLocation() + ThirdPersonCamera->GetForwardVector() * LineTraceLength,
// 			FQuat(), InteractableObjectTypeStruct, FCollisionShape::MakeSphere(10.f))
// 			)
// 		{
// 			ActorLookingAt = HitResult.GetActor();
// #if WITH_EDITOR
// 			DrawDebugString(GetWorld(), HitResult.Location, ActorLookingAt->GetHumanReadableName(), nullptr, FColor::Black, 0.f);
// #endif
// 		}
// 		else
// 		{
// 			ActorLookingAt = nullptr;
// 		}
// 	}
// }
//
// void AQyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
// {
// 	Super::SetupPlayerInputComponent(PlayerInputComponent);
//
// 	QyCharacterInputComponent->InitializeCharacterInput(PlayerInputComponent);
// }
//
// // Add camera work
// void AQyCharacter::ApplyCurrentPerspective()
// {
// 	if (CurrentPerspective == EPerspective::FirstPerson)
// 	{
// 		FirstPersonCamera->SetActive(true);
// 		ThirdPersonCamera->SetActive(false);
// 		bUseControllerRotationYaw = true;
// 	}
// 	else if (CurrentPerspective == EPerspective::ThirdPerson)
// 	{
// 		ThirdPersonCamera->SetActive(true);
// 		FirstPersonCamera->SetActive(false);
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
// void AQyCharacter::Server_SetRotationToCurrentMovement_Implementation()
// {
// 	// Set controller rotation to MovementRotation
// 	const FRotator MovementRotation = FRotator(0, GetControlRotation().Yaw, 0);
// 	SetActorRotation(MovementRotation); 
// }
//
// bool AQyCharacter::CanDisplayWidget() const
// {
// 	if (this)
// 		if (InventoryManager && GetQyPlayerController())
// 			if (GetQyPlayerController()->GetMainWidget())
// 				return true;
// 	return false;
// }
//
// void AQyCharacter::Interact()
// {
// 	if (ActorLookingAt) if (ActorLookingAt->Implements<UInteractableInterface>())
// 	{
// 		Cast<IInteractableInterface>(ActorLookingAt)->BeingInteracted(this);
// 	}
// }
//
// void AQyCharacter::Server_TryAddAndDestroyItem_Implementation(AItemPickupActor* ItemEquipActor)
// {
// 	// Check if actor is valid, in case player cheat to spawn actors, idk..
// 	if (!IsValid(ItemEquipActor))
// 	{
// 		return;
// 	}
// 	if (!ItemEquipActor->ItemObjectClass)
// 	{
// 		PRINT(Red, "Tried to picked up an item without ItemObjectClass.")
// 		return;
// 	}
// 	
// 	if (GetInventoryManager()->TryAddItem(ItemEquipActor->ItemObjectClass.GetDefaultObject()))
// 	{
// 		ItemEquipActor->Destroy();
// 	}
// }
//
// void AQyCharacter::Server_SpawnItem_Implementation(const AQyItem* ItemToSpawn)
// {
// 	if (!ItemToSpawn->Data.ItemObject->ItemPickupActorClass)
// 	{
// 		PRINT(Red, "AQyCharacter::Server_SpawnItem: Item have no PickupActor class.")
// 		return;
// 	}
// 	// Make sure spawn with the same distance no matter where the camera facing
// 	FVector SpawnDirection = FirstPersonCamera->GetForwardVector();
// 	SpawnDirection.Z = 0.f;
// 	SpawnDirection.Normalize();
// 	const FTransform LocalSpawnLocation = FTransform(FirstPersonCamera->GetComponentLocation()
// 		+ SpawnDirection * DropItemDistance);
//
// 	// Loop through item quantity and spawn all of them
// 	for (int i = 0; i < ItemToSpawn->Data.Quantity; i++)
// 	{
// 		GetWorld()->SpawnActor<AItemPickupActor>(ItemToSpawn->Data.ItemObject->ItemPickupActorClass, LocalSpawnLocation)->SetOwner(this);
// 	}
// }
//
// AQyPlayerController* AQyCharacter::GetQyPlayerController() const
// {
// 	if (GetController())
// 		return GetController<AQyPlayerController>();
// 	return nullptr;
// }
//
// AQyPlayerState* AQyCharacter::GetQyPlayerState() const
// {
// 	if (GetPlayerState())
// 		return GetPlayerState<AQyPlayerState>();
// 	return nullptr;
// }
