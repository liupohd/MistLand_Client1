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
	
	TSharedPtr<class SVerticalBox> InventoryList;
	TSharedPtr<class STextBlock> GoldText;
	TSharedPtr<class SVerticalBox> BackpackList;
	TSharedPtr<class SVerticalBox> RecyclePreviewList;
	TSharedPtr<class SVerticalBox> EquippedList;
	EItemTab CurrentTab = EItemTab::All;
	EItemColor CurrentColorFilter = EItemColor::None;
	bool bRecycleMode = false;

	FReply OnCloseClicked();
	FReply OnTabClicked(EItemTab Tab);
	FReply OnColorFilterClicked(EItemColor Color);
	FReply OnUseClicked(int32 SlotIndex);
	FReply OnMoveToBackpackClicked(int32 SlotIndex);
	FReply OnMoveToInventoryClicked(int32 SlotIndex);
	FReply OnRecycleModeClicked();
	FReply OnAddToRecycleClicked(int32 SlotIndex);
	FReply OnExecuteRecycleClicked();
	FReply OnUnequipClicked(EEquipSlot Slot);
	
	void RebuildInventoryList();
	void RebuildBackpackList();
	void RebuildRecyclePreview();
	void RebuildEquippedList();
};
