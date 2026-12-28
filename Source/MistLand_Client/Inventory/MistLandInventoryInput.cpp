#include "MistLandInventoryInput.h"
#include "MistLandInventoryHUD.h"
#include "MistLandInventoryComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Components/InputComponent.h"
#include "Engine/Engine.h"

UMistLandInventoryInput::UMistLandInventoryInput()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UMistLandInventoryInput::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UMistLandInventoryInput::BindInput);
}

void UMistLandInventoryInput::BindInput()
{
	APawn* Pawn = Cast<APawn>(GetOwner());
	if (!Pawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("InventoryInput: No pawn"));
		return;
	}

	APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
	if (!PC)
	{
		UE_LOG(LogTemp, Warning, TEXT("InventoryInput: No controller, retrying..."));
		GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UMistLandInventoryInput::BindInput);
		return;
	}

	if (!PC->InputComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("InventoryInput: No InputComponent, retrying..."));
		GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UMistLandInventoryInput::BindInput);
		return;
	}

	PC->InputComponent->BindKey(EKeys::I, IE_Pressed, this, &UMistLandInventoryInput::ToggleInventory);
	UE_LOG(LogTemp, Log, TEXT("Inventory input bound to I on %s"), *Pawn->GetName());
	PrimaryComponentTick.bCanEverTick = false;
}

void UMistLandInventoryInput::ToggleInventory()
{
	UE_LOG(LogTemp, Log, TEXT("I pressed!"));
	
	APawn* Pawn = Cast<APawn>(GetOwner());
	if (!Pawn) return;

	APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
	if (!PC) return;

	// Try to get HUD directly
	if (AMistLandInventoryHUD* HUD = Cast<AMistLandInventoryHUD>(PC->GetHUD()))
	{
		HUD->ToggleInventory();
		return;
	}

	// Fallback: create a simple message if HUD is wrong type
	UE_LOG(LogTemp, Warning, TEXT("HUD is not MistLandInventoryHUD. Make sure GameMode is set to MistLandInventoryGameMode"));
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("Set GameMode to MistLandInventoryGameMode in World Settings"));
	}
}
