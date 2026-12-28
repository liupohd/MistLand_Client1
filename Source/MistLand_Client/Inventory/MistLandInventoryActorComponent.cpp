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

	// Bind weapon events
	Inventory->OnWeaponEquipped.AddDynamic(this, &UMistLandInventoryActorComponent::OnWeaponEquipped);
	Inventory->OnWeaponUnequipped.AddDynamic(this, &UMistLandInventoryActorComponent::OnWeaponUnequipped);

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

void UMistLandInventoryActorComponent::OnWeaponEquipped(const FInventoryItem& Weapon)
{
	UE_LOG(LogTemp, Warning, TEXT(">>> WEAPON VISUAL: %s equipped!"), *Weapon.ItemName);
	// TODO: Spawn weapon mesh on character
}

void UMistLandInventoryActorComponent::OnWeaponUnequipped()
{
	UE_LOG(LogTemp, Warning, TEXT(">>> WEAPON VISUAL: unequipped"));
	// TODO: Remove weapon mesh from character
}

void UMistLandInventoryActorComponent::AddTestItems()
{
	if (!Inventory) return;

	// Consumables
	Inventory->AddToBag(1001, 10, false, EItemType::Consumable, EEquipSlot::None, TEXT("Pocao de HP"), 0, 0);
	Inventory->AddToBag(1002, 5, true, EItemType::Consumable, EEquipSlot::None, TEXT("Pocao de MP"), 0, 0);
	
	// Weapons (visual)
	Inventory->AddToBag(2001, 1, false, EItemType::Equipment, EEquipSlot::Weapon, TEXT("Espada de Ferro"), 1, 5);
	Inventory->AddToBag(2002, 1, false, EItemType::Equipment, EEquipSlot::Weapon, TEXT("Arco de Caca"), 1, 3);
	
	// Armor (no visual)
	Inventory->AddToBag(2003, 1, false, EItemType::Equipment, EEquipSlot::Chest, TEXT("Armadura de Couro"), 1, 3);
	Inventory->AddToBag(2004, 1, false, EItemType::Equipment, EEquipSlot::Helmet, TEXT("Elmo de Ferro"), 1, 2);
	Inventory->AddToBag(2005, 1, false, EItemType::Equipment, EEquipSlot::Ring1, TEXT("Anel Magico"), 2, 10);
	
	// Materials
	Inventory->AddToBag(3001, 20, false, EItemType::Material, EEquipSlot::None, TEXT("Minerio de Ferro"), 0, 0);
	
	Inventory->Gold = 1000;
	Inventory->Coin = 500;
}
