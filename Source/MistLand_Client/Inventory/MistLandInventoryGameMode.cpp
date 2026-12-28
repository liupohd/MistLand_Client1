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
	// Keep the third person character
	DefaultPawnClass = nullptr; // Will use the one from the map
}

void AMistLandInventoryGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Delay setup to ensure pawn and HUD are ready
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

	CurrentInventory->AddToBag(1001, 10, false, EItemType::Consumable, TEXT("Pocao de HP"));
	CurrentInventory->AddToBag(1002, 5, true, EItemType::Consumable, TEXT("Pocao de MP"));
	CurrentInventory->AddToBag(2001, 1, false, EItemType::Equipment, TEXT("Espada de Ferro"));
	CurrentInventory->AddToBag(3001, 20, false, EItemType::Material, TEXT("Minerio de Ferro"));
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
