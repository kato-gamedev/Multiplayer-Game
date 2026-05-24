// Copyright Nguyen Van Khiet - All Rights Reserved.


#include "QyCharacterInputComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "QyCharacter.h"
#include "QyPawnData.h"
#include "GameMode/QyExperience.h"
#include "GameMode/QyWorldSettings.h"
#include "GlobalHeader/QyGameplayTag.h"
#include "Input/QyInputConfiguration.h"
#include "Player/QyPlayerController.h"


void UQyCharacterInputComponent::InitializeCharacterInput(UInputComponent* PlayerInputComponent)
{
	if (!GetValid(Cast<AQyWorldSettings>(GetCharacter()->GetWorldSettings()))->GetCurrentExperience())
	{
		return;
	}
	
	AQyWorldSettings* CurrentWorldSettings = Cast<AQyWorldSettings>(GetCharacter()->GetWorldSettings());
	TSubclassOf<UQyExperience> CurrentExperience = CurrentWorldSettings->GetCurrentExperience();
	UQyInputConfiguration* InputConfiguration = CurrentExperience.GetDefaultObject()->PawnData->InputConfiguration;
	
	// INPUT MAPPING CONTEXT
	if (ULocalPlayer* LocalPlayer = GetCharacter()->GetController<APlayerController>()->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
		{
			Subsystem->ClearAllMappings();
			Subsystem->AddMappingContext(InputConfiguration->DefaultMappingContext, 0);
		}
	}
	
	// Third person project's binding
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	
	EnhancedInputComponent->BindAction(InputConfiguration->FindActionFromTag(TAG_PrimaryInput_Move), ETriggerEvent::Triggered, this, &ThisClass::Move);
	EnhancedInputComponent->BindAction(InputConfiguration->FindActionFromTag(TAG_PrimaryInput_Look), ETriggerEvent::Triggered, this, &ThisClass::Look);


	// My custom actions
	// EnhancedInputComponent->BindAction(GetQyPlayerController()->InventoryAction, ETriggerEvent::Started, GetQyPlayerController(), &AQyPlayerController::ToggleInventoryVisibility);
	// EnhancedInputComponent->BindAction(GetQyPlayerController()->EquipAction, ETriggerEvent::Started, this, &AQyCharacter::Interact);
	// EnhancedInputComponent->BindAction(GetQyPlayerController()->SwitchPerspectiveAction, ETriggerEvent::Started, this, &AQyCharacter::SwitchPerspective);
	// for (int i = 0; i < GetQyPlayerController()->NineSlotAction.Num(); i++)
	// {
	// 	EnhancedInputComponent->BindAction(GetQyPlayerController()->NineSlotAction[i], ETriggerEvent::Started, this, &AQyCharacterBase::B1_EquipSlot, i + 1);
	// }
	// EnhancedInputComponent->BindAction(GetQyPlayerController()->UnequipAction, ETriggerEvent::Started, this, &AQyCharacterBase::B1_UnequipCurrentItem);

}

void UQyCharacterInputComponent::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	const FVector2D LookAxisVector = Value.Get<FVector2D>();
	
	// if (LimitLook)
	// {
	// 	const float CurrentYaw = GetQyPlayerController()->GetControlRotation().Yaw;
	// 	const float CurrentPitch = GetQyPlayerController()->GetControlRotation().Pitch;
	// 	const float MinYaw = CurrentLimitLookRotator.Yaw - YawLimitLookOffset;
	// 	const float MaxYaw = CurrentLimitLookRotator.Yaw + YawLimitLookOffset;
	// 	const float MinPitch = CurrentLimitLookRotator.Pitch - PitchLimitLookOffset;
	// 	const float MaxPitch = CurrentLimitLookRotator.Pitch + PitchLimitLookOffset;
	// 	const float ClampedYaw = FMath::Clamp(CurrentYaw + LookAxisVector.X, MinYaw, MaxYaw);
	// 	const float ClampedPitch = FMath::Clamp(CurrentPitch - LookAxisVector.Y, MinPitch, MaxPitch);
	// 	
	// 	GetQyPlayerController()->SetControlRotation(FRotator(ClampedPitch, ClampedYaw, 0));
	// }
	// else
	// {
	// add yaw and pitch input to controller
	GetCharacter()->AddControllerYawInput(LookAxisVector.X);
	GetCharacter()->AddControllerPitchInput(LookAxisVector.Y);
}

void UQyCharacterInputComponent::Move(const FInputActionValue& Value)
{
	// This is to solve the 1 frame action input when open inventory while running, cause the HasMovingInput
	// being set back to true
	// if (GetQyPlayerController()->MappingContextState != EMappingContextState::GeneralMapping)
	// {
	// 	EndMove();
	// 	return;
	// }
	
	//if (!QyAbilitySystemComponent->GetIfCanNotMoveTagExist())
	{
	
		// Set X and Y input from action data
		const FVector2D InputVector = Value.Get<FVector2D>();
		const float XInput = InputVector.X;
		const float YInput = InputVector.Y;
		// Set controller rotation to MovementRotation
		const FRotator MovementRotation = FRotator(0, GetCharacter()->GetControlRotation().Yaw, 0);
		GetCharacter()->SetActorRotation(MovementRotation);
		// if (CurrentPerspective == EPerspective::ThirdPerson && HasAuthority() == false)
		// {
		// 	Server_SetRotationToCurrentMovement();
		// }

		// Add movement input based on MovementRotation
		// I have no fucking idea why i don't have to move the character on the server and it still works
		// But hey, if the thing worked, don't touch it.
		FVector MovementDirection = MovementRotation.RotateVector(FVector(0, 1, 0));
		GetCharacter()->AddMovementInput(MovementDirection, XInput);
		MovementDirection = MovementRotation.RotateVector(FVector(1, 0, 0));
		GetCharacter()->AddMovementInput(MovementDirection, YInput);
	}
}

ACharacter* UQyCharacterInputComponent::GetCharacter() const
{
	return Cast<ACharacter>(GetOwner());
}
