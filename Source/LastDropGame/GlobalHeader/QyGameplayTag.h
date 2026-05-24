#pragma once
 
#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

// Can use a namespace here if needed

// Primary enhanced input actions
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_PrimaryInput_Move);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_PrimaryInput_Look);

// Storage information
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Storage_Type_RequireCommit);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Storage_Type_NonCommit);

// Item information
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Item_Type_Weapon);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Item_Type_Helmet);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Item_Type_Armor);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Item_Type_Pant);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Item_Type_Boot);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Item_Type_None);

// Old action chain system
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_State_ActionChain);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_State_ActionChain_Free);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_State_ActionChain_Busy);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_State_ActionChain_CanChain);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_State_ActionChain_Chained);

// Ability tag
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_AbilityChannel_General);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_AbilityChannel_Move);

// I don't know what is this
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Input_State_Moving);

// This will be on ActivationOwnedTags of GA, to counter movement GE
// If character doesn't have TAG_MovementStatus_CanNotMove, they can idle, walk, run
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_MovementStatus_CanNotMove);

// Status effect
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_StatusEffect_Blocking);
