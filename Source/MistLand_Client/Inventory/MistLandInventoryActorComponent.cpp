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
		
		// UI Only - blocks game input including camera
		FInputModeUIOnly InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
		
		bInventoryOpen = true;
		UE_LOG(LogTemp, Log, TEXT("Inventory opened (UI Only mode)"));
	}
}

void UMistLandInventoryActorComponent::OnWeaponEquipped(const FInventoryItem& Weapon)
{
	UE_LOG(LogTemp, Warning, TEXT(">>> WEAPON VISUAL: %s equipped!"), *Weapon.ItemName);
}

void UMistLandInventoryActorComponent::OnWeaponUnequipped()
{
	UE_LOG(LogTemp, Warning, TEXT(">>> WEAPON VISUAL: unequipped"));
}

void UMistLandInventoryActorComponent::AddTestItems()
{
	if (!Inventory) return;

	// Consumables (stack 99)
	Inventory->AddToBag(1001, 10, false, EItemType::Consumable, EEquipSlot::None, EItemColor::Green, 99, TEXT("Pocao de HP"), 0, 0);
	Inventory->AddToBag(1002, 5, true, EItemType::Consumable, EEquipSlot::None, EItemColor::Blue, 99, TEXT("Pocao de MP"), 0, 0);
	
	// Weapons (stack 1)
	Inventory->AddToBag(2001, 1, false, EItemType::Equipment, EEquipSlot::Weapon, EItemColor::Green, 1, TEXT("Espada de Ferro"), 1, 5);
	Inventory->AddToBag(2002, 1, false, EItemType::Equipment, EEquipSlot::Weapon, EItemColor::Blue, 1, TEXT("Arco de Caca"), 1, 3);
	Inventory->AddToBag(2006, 1, false, EItemType::Equipment, EEquipSlot::Weapon, EItemColor::Purple, 1, TEXT("Lamina Sombria"), 2, 15);
	Inventory->AddToBag(2007, 1, false, EItemType::Equipment, EEquipSlot::Weapon, EItemColor::Orange, 1, TEXT("Machado Lendario"), 3, 25);
	
	// Armor (stack 1)
	Inventory->AddToBag(2003, 1, false, EItemType::Equipment, EEquipSlot::Chest, EItemColor::Green, 1, TEXT("Armadura de Couro"), 1, 3);
	Inventory->AddToBag(2004, 1, false, EItemType::Equipment, EEquipSlot::Helmet, EItemColor::Blue, 1, TEXT("Elmo de Ferro"), 1, 2);
	Inventory->AddToBag(2005, 1, false, EItemType::Equipment, EEquipSlot::Ring1, EItemColor::Purple, 1, TEXT("Anel Magico"), 2, 10);
	Inventory->AddToBag(2008, 1, false, EItemType::Equipment, EEquipSlot::Cape, EItemColor::Red, 1, TEXT("Capa de Fogo"), 4, 50);
	
	// Materials (stack 99) - 150 will create 2 stacks
	Inventory->AddToBag(3001, 150, false, EItemType::Material, EEquipSlot::None, EItemColor::Green, 99, TEXT("Minerio de Ferro"), 0, 0);
	
	Inventory->Gold = 1000;
	Inventory->Coin = 500;
}
