// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryComponent.h"
#include "ItemDefinition.h"

DEFINE_LOG_CATEGORY(LogInventory);

// Sets default values for this component's properties
UInventoryComponent::UInventoryComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogInventory, Warning, TEXT("Begin Play has been started"));
	UE_LOG(LogInventory, Error, TEXT("Inventory has been build wrong"));
	UE_LOG(LogInventory, Display, TEXT("This is dislay message"));

	// ...
	
}


bool UInventoryComponent::AddItem(UItemDefinition* ItemDefinition) 
{

	if (!IsValid(ItemDefinition) || ItemDefinition->ItemId.IsNone() || ItemDefinition->ObjectSize <= 0 || ItemDefinition->ObjectSize > MaxSlots) {
		return false;
	}

	if (GetUsedSlots() + ItemDefinition->ObjectSize > MaxSlots) {
		return false;
	}
	
	FInventorySlot NewSlot;
	NewSlot.ItemData = ItemDefinition;

	InventorySlots.Add(NewSlot);
	return true;
}

bool UInventoryComponent::RemoveItem(int32 ItemIndex) {

	bool IsValid = InventorySlots.IsValidIndex(ItemIndex);
	if (IsValid != true) {
		return false;
	}

	InventorySlots.RemoveAt(ItemIndex);
	return true;
}

int32 UInventoryComponent::GetUsedSlots() const {

	int32 UsedSlots = 0;
	for (int i = 0; i < InventorySlots.Num(); i++) {
		if (!IsValid(InventorySlots[i].ItemData) || InventorySlots[i].ItemData->ObjectSize <= 0) {
			continue;
		}
		UsedSlots += InventorySlots[i].ItemData->ObjectSize;
	}

	return UsedSlots;
}

int32 UInventoryComponent::GetRemainingSlots() const {

	int RemainingSlots = MaxSlots - GetUsedSlots();

	return RemainingSlots;
}

FInventorySlot UInventoryComponent::GetItem(int32 ItemIndex) const {

	bool IsValid = InventorySlots.IsValidIndex(ItemIndex);
	if (IsValid != true) {
		return FInventorySlot();
	} 
	
	return InventorySlots[ItemIndex];
}

TArray<FInventorySlot> UInventoryComponent::GetInventoryContents() const {

	return InventorySlots;
}

bool UInventoryComponent::HasItem(UItemDefinition* ItemDefinition) const {

	if (!IsValid(ItemDefinition) ||  ItemDefinition->ItemId.IsNone()) {
		return false;
	}

	for (int i = 0; i < InventorySlots.Num(); i++) {
		if (IsValid(InventorySlots[i].ItemData) && ItemDefinition->ItemId == InventorySlots[i].ItemData->ItemId) {
			return true;
		}
	}

	return false;
}