# Unreal Engine 5.6 – Inventory Component

## Overview

A C++ inventory component developed in Unreal Engine 5.6 as part of the game project.

The component is designed to manage inventory slots, track item sizes and enforce inventory capacity limits.

**Development status:** Work in progress.

## Current Features

- **Inventory slots:** Stores item information using a custom `FInventorySlot` structure.
- **Item identification:** Uses `FName` to identify individual items.
- **Item size:** Each inventory slot stores the size occupied by its item.
- **Capacity limit:** Supports a configurable maximum inventory capacity, set to 10 by default.
- **AddItem function:** Allows items to be added while checking inventory capacity.
-  **Item definitions:** Uses a custom `UItemDefinition` class to create reusable item data assets in Unreal Engine. Inventory slots now reference an item definition instead of storing individual item properties directly.

### Current Implementations

The `AddItem` function currently:

1. Checks that the item ID is valid.
2. Checks that the item size is positive.
3. Rejects items larger than the total inventory capacity.
4. Rejects an item if adding it would exceed the capacity.
5. Adds the item to the inventory if all checks pass.

The `RemoveItem` function currently:

1. Checks whether the specified item ID exists in the inventory.
2. Searches the inventory for an item matching the provided ID.
3. Removes the item if it is found.
4. Returns the appropriate result depending on whether the item was successfully removed.

The `Inventory capacity calculation` functions currently:

1. GetUsedSlots() calculates the total number of slots occupied by all items in the inventory.
2. GetRemainingSlots() calculates the available space by subtracting the used slots from the maximum inventory capacity.
3. These functions allow inventory capacity to be checked and retrieved whenever needed, without duplicating the calculation logic.

The `Get Item` functions currently:

1. Checks whether the requested inventory index is valid.
2. Returns the item at that index if valid.
3. Returns a default FInventorySlot if the index is invalid.

The `GetInventoryContents` function currently:

1. Returns the complete inventory array (InventorySlots) by value.
2. Provides access to the inventory contents without modifying the original array.

The `HasItem` function currently:

1. Checks whether the provided item ID is valid.
2. Searches the inventory for an item with a matching ID.
3. Returns true if the item is found, otherwise returns false.

The `ItemDefinition` system currently:

1. Provides a custom item definition class that can be used to create data assets in Unreal Engine.
2. Allows item properties, such as the item ID and size, to be defined in individual data assets.
3. Provides a reusable way to store and manage item information separately from the inventory component.

The `ItemPickup` actor currently:

1. Allows an item to be placed in the game world and assigned an ItemDefinition data asset through the Unreal Engine editor.
2. Uses the assigned item definition to determine which item is available for the player to pick up.

Items are stored as separate entries.

## Technical Details

| Component | Implementation |
|---|---|
| Engine | Unreal Engine 5.6 |
| Language | C++ |
| Inventory storage | `TArray<FInventorySlot>` |
| Item identifier | `UItemDefinition` |
| Item size | `UItemDefinition` |
| Default capacity | 10 |

## Project Structure

- `InventoryComponent.h` – Inventory component declaration and `FInventorySlot` structure.
- `InventoryComponent.cpp` – Inventory component implementation and item management logic.
- `ItemDefinition.h` – Item definition class declaration.
- `ItemDefinition.cpp` – Item definition class implementation.
- `ItemPichup.h` – Item Pickup actor class declaration.
- `ItemPickup.cpp` – Item Pickup actor class implementation.

## Planned Features

- Player Interaction and Item Collection.
- Add inventory UI.
- Explore crafting and multiplayer functionality.

## Development Notes

This repository documents the development progress of the inventory component. Features listed under Planned Features are not yet implemented.
