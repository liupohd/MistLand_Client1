#include "MistLandInventoryHUD.h"
#include "MistLandInventorySlate.h"
#include "MistLandInventoryComponent.h"
#include "Engine/Engine.h"

void AMistLandInventoryHUD::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("MistLandInventoryHUD BeginPlay"));
}

void AMistLandInventoryHUD::SetInventory(UMistLandInventoryComponent* InInventory)
{
	Inventory = InInventory;
	UE_LOG(LogTemp, Log, TEXT("HUD received inventory"));
}

void AMistLandInventoryHUD::ToggleInventory()
{
	UE_LOG(LogTemp, Log, TEXT("HUD ToggleInventory called. Inventory=%s"), Inventory ? TEXT("valid") : TEXT("null"));
	
	if (!Inventory)
	{
		UE_LOG(LogTemp, Warning, TEXT("No inventory set on HUD"));
		return;
	}

	APlayerController* PC = GetOwningPlayerController();
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("No player controller"));
		return;
	}

	if (bInventoryOpen)
	{
		if (InventoryWidget.IsValid())
		{
			GEngine->GameViewport->RemoveViewportWidgetContent(InventoryWidget.ToSharedRef());
		}
		PC->SetShowMouseCursor(false);
		PC->SetInputMode(FInputModeGameOnly());
		bInventoryOpen = false;
		UE_LOG(LogTemp, Log, TEXT("Inventory closed"));
	}
	else
	{
		if (!InventoryWidget.IsValid())
		{
			InventoryWidget = SNew(SMistLandInventory).Inventory(Inventory);
			UE_LOG(LogTemp, Log, TEXT("Created inventory widget"));
		}
		else
		{
			InventoryWidget->Refresh();
		}

		GEngine->GameViewport->AddViewportWidgetContent(InventoryWidget.ToSharedRef());
		PC->SetShowMouseCursor(true);
		PC->SetInputMode(FInputModeGameAndUI());
		bInventoryOpen = true;
		UE_LOG(LogTemp, Log, TEXT("Inventory opened"));
	}
}
