#include "MistLandInventoryActorComponent.h"
#include "MistLandInventoryComponent.h"
#include "MistLandInventorySlate.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "Engine/Engine.h"

UMistLandInventoryActorComponent::UMistLandInventoryActorComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UMistLandInventoryActorComponent::BeginPlay()
{
	Super::BeginPlay();

	APawn* Pawn = Cast<APawn>(GetOwner());
	if (!Pawn) return;

	Inventory = NewObject<UMistLandInventoryComponent>(Pawn, TEXT("Inventory"));
	Inventory->RegisterComponent();
	Pawn->AddInstanceComponent(Inventory);

	AddTestItems();

	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UMistLandInventoryActorComponent::BindInput);
}

void UMistLandInventoryActorComponent::BindInput()
{
	APawn* Pawn = Cast<APawn>(GetOwner());
	if (!Pawn) return;

	APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
	if (!PC || !PC->InputComponent)
	{
		GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UMistLandInventoryActorComponent::BindInput);
		return;
	}

	PC->InputComponent->BindKey(EKeys::I, IE_Pressed, this, &UMistLandInventoryActorComponent::ToggleInventory);
	UE_LOG(LogTemp, Log, TEXT("Inventory bound to I on %s"), *Pawn->GetName());
}

void UMistLandInventoryActorComponent::ToggleInventory()
{
	if (!Inventory || !GEngine || !GEngine->GameViewport) return;

	APawn* Pawn = Cast<APawn>(GetOwner());
	if (!Pawn) return;

	APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
	if (!PC) return;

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

void UMistLandInventoryActorComponent::AddTestItems()
{
	if (!Inventory) return;

	// Consumables (no recycle)
	Inventory->AddToBag(1001, 10, false, EItemType::Consumable, TEXT("Pocao de HP"), 0, 0);
	Inventory->AddToBag(1002, 5, true, EItemType::Consumable, TEXT("Pocao de MP"), 0, 0);
	
	// Equipment with recycle data
	// RecyclType 1 = basic material, RecyclGet = amount per item
	Inventory->AddToBag(2001, 1, false, EItemType::Equipment, TEXT("Espada de Ferro"), 1, 5);
	Inventory->AddToBag(2002, 1, false, EItemType::Equipment, TEXT("Armadura de Couro"), 1, 3);
	Inventory->AddToBag(2003, 1, false, EItemType::Equipment, TEXT("Anel Magico"), 2, 10);
	
	// Materials
	Inventory->AddToBag(3001, 20, false, EItemType::Material, TEXT("Minerio de Ferro"), 0, 0);
	
	Inventory->Gold = 1000;
	Inventory->Coin = 500;
}
