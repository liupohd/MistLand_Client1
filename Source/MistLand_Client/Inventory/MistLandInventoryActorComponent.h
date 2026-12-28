#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MistLandInventoryActorComponent.generated.h"

class UMistLandInventoryComponent;
class SMistLandInventory;
struct FInventoryItem;

UCLASS(ClassGroup=(MistLand), meta=(BlueprintSpawnableComponent))
class MISTLAND_CLIENT_API UMistLandInventoryActorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMistLandInventoryActorComponent();

	UPROPERTY(BlueprintReadOnly, Category="Inventory")
	TObjectPtr<UMistLandInventoryComponent> Inventory;

protected:
	virtual void BeginPlay() override;

private:
	void BindInput();
	void ToggleInventory();
	void AddTestItems();

	UFUNCTION()
	void OnWeaponEquipped(const FInventoryItem& Weapon);

	UFUNCTION()
	void OnWeaponUnequipped();

	TSharedPtr<SMistLandInventory> InventoryWidget;
	bool bInventoryOpen = false;
};
