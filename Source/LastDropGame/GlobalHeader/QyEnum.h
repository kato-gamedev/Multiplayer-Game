#pragma once

UENUM(BlueprintType)
enum class EPlayerConnectionType : uint8
{
	Unidentified,
	ServerPlayer,
	ClientPlayer
};

UENUM(BlueprintType)
enum class EInventoryState : uint8
{
	Open,
	Closed
};

UENUM(BlueprintType)
enum class EExternalStorageState : uint8
{
	HaveExternalStorage,
	NoExternalStorage
};

UENUM(BlueprintType)
enum class EPerspective : uint8
{
	FirstPerson,
	ThirdPerson
};

UENUM(BlueprintType)
enum class EMappingContextState : uint8
{
	LoadingScreenMapping,
	GeneralMapping,
	InventoryMapping
};

UENUM(BlueprintType)
enum class EExternalState : uint8
{
	Set,
	NotSet
};

UENUM(BlueprintType)
enum class EStorageType : uint8
{
	InventoryStorage,
	EquipmentStorage,
	ExternalStorage,
	OneItemStorage,
	NoType
};

UENUM(BlueprintType)
enum class EMovingState : uint8
{
	Standing,
	Walking,
	Running
};

UENUM(BlueprintType)
enum class EActionChainState : uint8
{
	CanNotChain,
	CanChain
};

// Use for toggle AimOffset
UENUM(BlueprintType)
enum class EAttackState : uint8
{
	NotAttacking,
	Attacking
};