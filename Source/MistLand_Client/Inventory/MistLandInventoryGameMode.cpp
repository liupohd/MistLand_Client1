#include "MistLandInventoryGameMode.h"
#include "MistLandInventoryComponent.h"
#include "MistLandInventoryHUD.h"
#include "MistLandInventoryInput.h"
#include "MistLandSubsystem.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

AMistLandInventoryGameMode::AMistLandInventoryGameMode()
{
	HUDClass = AMistLandInventoryHUD::StaticClass();
	DefaultPawnClass = nullptr;
}

void AMistLandInventoryGameMode::BeginPlay()
{
	Super::BeginPlay();

	GetWorld()->GetTimerManager().SetTimerForNextTick([this]()
	{
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			if (APlayerController* PC = It->Get())
			{
				InventoryHUD = Cast<AMistLandInventoryHUD>(PC->GetHUD());
				UE_LOG(LogTemp, Log, TEXT("HUD: %s"), InventoryHUD ? TEXT("MistLandInventoryHUD") : TEXT("other"));
				
				if (APawn* Pawn = PC->GetPawn())
				{
					SetupInventoryForPawn(Pawn);
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("No pawn found"));
				}
			}
		}
	});
}

void AMistLandInventoryGameMode::SetupInventoryForPawn(APawn* Pawn)
{
	if (!Pawn) return;

	CurrentInventory = Pawn->FindComponentByClass<UMistLandInventoryComponent>();
	if (!CurrentInventory)
	{
		CurrentInventory = NewObject<UMistLandInventoryComponent>(Pawn, TEXT("InventoryComponent"));
		CurrentInventory->RegisterComponent();
		Pawn->AddInstanceComponent(CurrentInventory);
	}

	UMistLandInventoryInput* Input = Pawn->FindComponentByClass<UMistLandInventoryInput>();
	if (!Input)
	{
		Input = NewObject<UMistLandInventoryInput>(Pawn, TEXT("InventoryInput"));
		Input->RegisterComponent();
		Pawn->AddInstanceComponent(Input);
	}

	if (UGameInstance* GI = UGameplayStatics::GetGameInstance(this))
	{
		if (UMistLandSubsystem* Subsystem = GI->GetSubsystem<UMistLandSubsystem>())
		{
			Subsystem->SetInventory(CurrentInventory);
		}
	}

	// Consumables (stack 99)
	CurrentInventory->AddToBag(1001, 10, false, EItemType::Consumable, EEquipSlot::None, EItemColor::Green, 99, TEXT("Pocao de HP"), 0, 0);
	CurrentInventory->AddToBag(1002, 5, true, EItemType::Consumable, EEquipSlot::None, EItemColor::Blue, 99, TEXT("Pocao de MP"), 0, 0);
	
	// Weapons (stack 1)
	CurrentInventory->AddToBag(2001, 1, false, EItemType::Equipment, EEquipSlot::Weapon, EItemColor::Green, 1, TEXT("Espada de Ferro"), 1, 5);
	CurrentInventory->AddToBag(2002, 1, false, EItemType::Equipment, EEquipSlot::Weapon, EItemColor::Blue, 1, TEXT("Arco de Caca"), 1, 3);
	CurrentInventory->AddToBag(2006, 1, false, EItemType::Equipment, EEquipSlot::Weapon, EItemColor::Purple, 1, TEXT("Lamina Sombria"), 2, 15);
	CurrentInventory->AddToBag(2007, 1, false, EItemType::Equipment, EEquipSlot::Weapon, EItemColor::Orange, 1, TEXT("Machado Lendario"), 3, 25);
	
	// Armor (stack 1)
	CurrentInventory->AddToBag(2003, 1, false, EItemType::Equipment, EEquipSlot::Chest, EItemColor::Green, 1, TEXT("Armadura de Couro"), 1, 3);
	CurrentInventory->AddToBag(2004, 1, false, EItemType::Equipment, EEquipSlot::Helmet, EItemColor::Blue, 1, TEXT("Elmo de Ferro"), 1, 2);
	CurrentInventory->AddToBag(2005, 1, false, EItemType::Equipment, EEquipSlot::Ring1, EItemColor::Purple, 1, TEXT("Anel Magico"), 2, 10);
	CurrentInventory->AddToBag(2008, 1, false, EItemType::Equipment, EEquipSlot::Cape, EItemColor::Red, 1, TEXT("Capa de Fogo"), 4, 50);
	
	// Materials (stack 999)
	CurrentInventory->AddToBag(3001, 150, false, EItemType::Material, EEquipSlot::None, EItemColor::Green, 99, TEXT("Minerio de Ferro"), 0, 0);
	
	CurrentInventory->Gold = 1000;
	CurrentInventory->Coin = 500;

	if (InventoryHUD)
	{
		InventoryHUD->SetInventory(CurrentInventory);
	}

	UE_LOG(LogTemp, Log, TEXT("Inventory ready on %s. Press I to open."), *Pawn->GetName());
}

void AMistLandInventoryGameMode::ToggleInventory()
{
	UE_LOG(LogTemp, Log, TEXT("GameMode ToggleInventory. HUD=%s"), InventoryHUD ? TEXT("valid") : TEXT("null"));
	if (InventoryHUD)
	{
		InventoryHUD->ToggleInventory();
	}
}
