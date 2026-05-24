
// MUST INCLUDE
#include "Struct/Inventory/FmInventoryTile.h"

// MY INCLUDE

FmInventoryTile::FmInventoryTile()
{
	SlotIndex = 0;
	HasItem = false;
}

FmInventoryTile::FmInventoryTile(int InSlotIndex)
{
	SlotIndex = InSlotIndex;
	HasItem = false;
}