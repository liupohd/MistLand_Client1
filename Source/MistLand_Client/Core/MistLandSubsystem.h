#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MistLandSubsystem.generated.h"

class UMistLandInventoryComponent;

/**
 * Central subsystem that manages MistLand systems.
 * Inventory, and future systems (skills, base, etc.) should be accessed through here.
 */
UCLASS()
class MISTLAND_CLIENT_API UMistLandSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// Inventory
	UFUNCTION(BlueprintCallable, Category="MistLand")
	UMistLandInventoryComponent* GetInventory() const { return Inventory; }

	UFUNCTION(BlueprintCallable, Category="MistLand")
	void SetInventory(UMistLandInventoryComponent* InInventory);

	// Future systems can be added here
	// UFUNCTION(BlueprintCallable, Category="MistLand")
	// UMistLandSkillComponent* GetSkills() const;

private:
	UPROPERTY()
	UMistLandInventoryComponent* Inventory;
};
