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
	TSharedPtr<class SVerticalBox> ItemList;
	TSharedPtr<class STextBlock> GoldText;
	EItemTab CurrentTab = EItemTab::All;

	FReply OnCloseClicked();
	FReply OnTabClicked(EItemTab Tab);
	FReply OnUseClicked(int32 SlotIndex);
	void RebuildList();
};
