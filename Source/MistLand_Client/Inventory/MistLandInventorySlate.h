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

	// Public for drag widget
	FReply OnSlotClicked(int32 SlotIndex);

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

	static constexpr int32 GridColumns = 6;
	static constexpr float SlotSize = 60.f;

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
	
	void RebuildInventoryGrid();
	void RebuildBackpackList();
	void RebuildRecyclePreview();
	void RebuildEquippedList();
	
	TSharedRef<SWidget> CreateSlotWidget(const FInventoryItem& Item, int32 SlotIndex, bool bIsBackpack = false);
};

// Draggable slot widget
class SDraggableSlot : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDraggableSlot) {}
		SLATE_ARGUMENT(FInventoryItem, Item)
		SLATE_ARGUMENT(int32, SlotIndex)
		SLATE_ARGUMENT(bool, bIsBackpack)
		SLATE_ARGUMENT(SMistLandInventory*, Owner)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	virtual FReply OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	virtual FReply OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	virtual FReply OnDragDetected(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;

private:
	FInventoryItem Item;
	int32 SlotIndex = -1;
	bool bIsBackpack = false;
	SMistLandInventory* Owner = nullptr;
};
