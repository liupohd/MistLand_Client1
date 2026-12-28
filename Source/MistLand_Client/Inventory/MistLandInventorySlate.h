#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "MistLandInventoryComponent.h"

class SMistLandInventory : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SMistLandInventory) {}
		SLATE_ARGUMENT(UMistLandInventoryComponent*, Inventory)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	void Refresh();

private:
	UMistLandInventoryComponent* Inventory = nullptr;
	
	// Right panel - main inventory
	TSharedPtr<class SVerticalBox> InventoryList;
	TSharedPtr<class STextBlock> GoldText;
	EItemTab CurrentTab = EItemTab::All;

	// Left panel - backpack (mochila)
	TSharedPtr<class SVerticalBox> BackpackList;

	FReply OnCloseClicked();
	FReply OnTabClicked(EItemTab Tab);
	FReply OnUseClicked(int32 SlotIndex);
	FReply OnMoveToBackpackClicked(int32 SlotIndex);
	FReply OnMoveToInventoryClicked(int32 SlotIndex);
	
	void RebuildInventoryList();
	void RebuildBackpackList();
};
