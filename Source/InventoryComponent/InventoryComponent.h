// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryComponent.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogInventory, Log, All);


class UItemDefinition;

USTRUCT(BlueprintType)
struct FInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TObjectPtr<UItemDefinition> ItemData = nullptr;

};



UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DRAINRATS_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable)
	bool AddItem(UItemDefinition* ItemDefinition);

public: UFUNCTION(BlueprintCallable)
	  bool RemoveItem(int32 ItemIndex);

public: UFUNCTION(BlueprintPure)
	  int32 GetUsedSlots() const;

public: UFUNCTION(BlueprintPure)
	  int32 GetRemainingSlots() const;

public: UFUNCTION(BlueprintPure)
	  FInventorySlot GetItem(int32 ItemIndex) const;

public: UFUNCTION(BlueprintPure)
	  TArray<FInventorySlot> GetInventoryContents() const;

public: UFUNCTION(BlueprintPure)
	  bool HasItem(UItemDefinition* ItemDefinition) const;

public:
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	TArray<FInventorySlot> InventorySlots;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 MaxSlots = 10;


public:	
	// Sets default values for this component's properties
	UInventoryComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

};
