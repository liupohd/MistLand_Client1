#include "MistLandSubsystem.h"
#include "MistLandInventoryComponent.h"

void UMistLandSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	UE_LOG(LogTemp, Log, TEXT("MistLandSubsystem initialized"));
}

void UMistLandSubsystem::Deinitialize()
{
	Inventory = nullptr;
	Super::Deinitialize();
}

void UMistLandSubsystem::SetInventory(UMistLandInventoryComponent* InInventory)
{
	Inventory = InInventory;
	UE_LOG(LogTemp, Log, TEXT("Inventory registered in MistLandSubsystem"));
}
