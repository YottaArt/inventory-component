// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemPickup.h"
#include "Components/StaticMeshComponent.h"
#include "ItemDefinition.h"
#include "InventoryComponent.h"

// Sets default values
AItemPickup::AItemPickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	SetRootComponent(MeshComponent);

}

// Called when the game starts or when spawned
void AItemPickup::BeginPlay()
{
	Super::BeginPlay();
	
}

void AItemPickup::OnConstruction(const FTransform& Transform) {

	Super::OnConstruction(Transform);

	if (IsValid(ItemDefinition) && IsValid(ItemDefinition->WorldMesh)) {
		MeshComponent->SetStaticMesh(ItemDefinition->WorldMesh);
	}
	else {
		MeshComponent->SetStaticMesh(nullptr);
	}

}

bool AItemPickup::TryPickup(UInventoryComponent* TargetInventory) {

	if (!IsValid(TargetInventory) || !IsValid(ItemDefinition)) {
		return false;
	}
	else if (TargetInventory->AddItem(ItemDefinition)) {
		Destroy();
		return true;
	}
	else {
		return false;
	}

}