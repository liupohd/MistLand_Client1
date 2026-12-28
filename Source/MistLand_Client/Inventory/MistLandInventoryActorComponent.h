#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MistLandInventoryActorComponent.generated.h"

class SMistLandInventory;
class UMistLandInventoryComponent;

/**
 * Self-contained inventory component that handles input and UI.
 * Add this to any character and press I to open inventory.
 * Does not require a custom GameMode.
 */
UCLASS(ClassGroup=(MistLand), meta=(BlueprintSpawnableComponent))
class MISTLAND_CLIENT_API UMistLandInventoryActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMistLandInventoryActorComponent();

	virtual void BeginPlay() override;

private:
	UPROPERTY()
	UMistLandInventoryComponent* Inventory;

	TSharedPtr<SMistLandInventory> InventoryWidget;
	bool bInventoryOpen = false;

	void BindInput();
	void ToggleInventory();
	void AddTestItems();
};
