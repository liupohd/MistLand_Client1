#include "MistLandInventorySlate.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"

void SMistLandInventory::Construct(const FArguments& InArgs)
{
	Inventory = InArgs._Inventory;

	ChildSlot
	[
		SNew(SOverlay)
		+ SOverlay::Slot()
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Center)
		.Padding(30, 0, 0, 0)
		[
			SNew(SBox).WidthOverride(350).HeightOverride(600)
			[
				SNew(SBorder)
				.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.Padding(20)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 15)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("MOCHILA")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
						.Justification(ETextJustify::Center)
					]
					+ SVerticalBox::Slot().FillHeight(1)
					[
						SNew(SBorder).Padding(8)
						[
							SAssignNew(BackpackList, SVerticalBox)
						]
					]
				]
			]
		]
		+ SOverlay::Slot()
		.HAlign(HAlign_Right)
		.VAlign(VAlign_Center)
		.Padding(0, 0, 30, 0)
		[
			SNew(SBox).WidthOverride(450).HeightOverride(650)
			[
				SNew(SBorder)
				.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.Padding(20)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 15)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("INVENTARIO")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
						.Justification(ETextJustify::Center)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
					[
						SAssignNew(GoldText, STextBlock)
						.Text(FText::FromString(TEXT("Gold: 0")))
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 12)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1).Padding(3)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Todos"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::All)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(3)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Equip"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Equipment)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(3)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Consum"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Consumable)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(3)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Mat"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Material)
						]
					]
					+ SVerticalBox::Slot().FillHeight(1).Padding(0, 0, 0, 12)
					[
						SNew(SBorder).Padding(8)
						[
							SAssignNew(InventoryList, SVerticalBox)
						]
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
					[
						SNew(SBorder).Padding(5)
						[
							SAssignNew(RecyclePreviewList, SVerticalBox)
						]
					]
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1).Padding(3)
						[
							SNew(SButton)
							.Text(FText::FromString(TEXT("Reciclar")))
							.OnClicked(this, &SMistLandInventory::OnRecycleModeClicked)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(3)
						[
							SNew(SButton)
							.Text(FText::FromString(TEXT("Fechar")))
							.OnClicked(this, &SMistLandInventory::OnCloseClicked)
						]
					]
				]
			]
		]
	];

	Refresh();
}

void SMistLandInventory::Refresh()
{
	if (!Inventory) return;

	if (GoldText.IsValid())
	{
		GoldText->SetText(FText::FromString(FString::Printf(TEXT("Gold: %lld | Coin: %lld"), Inventory->Gold, Inventory->Coin)));
	}

	RebuildInventoryList();
	RebuildBackpackList();
	RebuildRecyclePreview();
}

void SMistLandInventory::RebuildInventoryList()
{
	if (!InventoryList.IsValid() || !Inventory) return;

	InventoryList->ClearChildren();

	for (int32 i = 0; i < Inventory->BagSlots.Num(); ++i)
	{
		const FInventoryItem& Item = Inventory->BagSlots[i];
		if (!Item.IsValid()) continue;

		bool bShow = false;
		switch (CurrentTab)
		{
		case EItemTab::All: bShow = true; break;
		case EItemTab::Equipment: bShow = Item.ItemType == EItemType::Equipment; break;
		case EItemTab::Consumable: bShow = Item.ItemType == EItemType::Consumable; break;
		case EItemTab::Material: bShow = Item.ItemType == EItemType::Material; break;
		}
		if (!bShow) continue;

		bool bInRecycle = Inventory->RecycleSlotIndices.Contains(i);
		FString BindStr = Item.bBind ? TEXT(" [B]") : TEXT("");
		FString RecyclStr = Item.CanRecycle() ? TEXT(" [R]") : TEXT("");
		FString SelectedStr = bInRecycle ? TEXT(" *") : TEXT("");
		FString Text = FString::Printf(TEXT("%s x%d%s%s%s"), *Item.ItemName, Item.Count, *BindStr, *RecyclStr, *SelectedStr);

		TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1)
			[
				SNew(SBorder).Padding(6)
				[
					SNew(STextBlock)
					.Text(FText::FromString(Text))
					.Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
				]
			];

		if (bRecycleMode && Item.CanRecycle())
		{
			Row->AddSlot().AutoWidth().Padding(5, 0, 0, 0)
			[
				SNew(SButton).Text(FText::FromString(TEXT("+"))).OnClicked(this, &SMistLandInventory::OnAddToRecycleClicked, i)
			];
		}
		else
		{
			Row->AddSlot().AutoWidth().Padding(5, 0, 0, 0)
			[
				SNew(SButton).Text(FText::FromString(TEXT("Usar"))).OnClicked(this, &SMistLandInventory::OnUseClicked, i)
			];
		}

		Row->AddSlot().AutoWidth().Padding(5, 0, 0, 0)
		[
			SNew(SButton).Text(FText::FromString(TEXT("->"))).OnClicked(this, &SMistLandInventory::OnMoveToBackpackClicked, i)
		];

		InventoryList->AddSlot().AutoHeight().Padding(3)
		[
			Row
		];
	}

	if (InventoryList->NumSlots() == 0)
	{
		InventoryList->AddSlot().AutoHeight()
		[
			SNew(STextBlock).Text(FText::FromString(TEXT("(Vazio)"))).Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
		];
	}
}

void SMistLandInventory::RebuildBackpackList()
{
	if (!BackpackList.IsValid() || !Inventory) return;

	BackpackList->ClearChildren();

	for (int32 i = 0; i < Inventory->StorageSlots.Num(); ++i)
	{
		const FInventoryItem& Item = Inventory->StorageSlots[i];
		if (!Item.IsValid()) continue;

		FString BindStr = Item.bBind ? TEXT(" [B]") : TEXT("");
		FString Text = FString::Printf(TEXT("%s x%d%s"), *Item.ItemName, Item.Count, *BindStr);

		BackpackList->AddSlot().AutoHeight().Padding(3)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1)
			[
				SNew(SBorder).Padding(6)
				[
					SNew(STextBlock)
					.Text(FText::FromString(Text))
					.Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
				]
			]
			+ SHorizontalBox::Slot().AutoWidth().Padding(5, 0, 0, 0)
			[
				SNew(SButton).Text(FText::FromString(TEXT("<-"))).OnClicked(this, &SMistLandInventory::OnMoveToInventoryClicked, i)
			]
		];
	}

	if (BackpackList->NumSlots() == 0)
	{
		BackpackList->AddSlot().AutoHeight()
		[
			SNew(STextBlock).Text(FText::FromString(TEXT("(Vazia)"))).Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
		];
	}
}

void SMistLandInventory::RebuildRecyclePreview()
{
	if (!RecyclePreviewList.IsValid() || !Inventory) return;

	RecyclePreviewList->ClearChildren();

	if (Inventory->RecycleSlotIndices.Num() == 0)
	{
		RecyclePreviewList->AddSlot().AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString(bRecycleMode ? TEXT("Selecione itens [R] para reciclar") : TEXT("")))
			.Font(FCoreStyle::GetDefaultFontStyle("Italic", 12))
		];
		return;
	}

	RecyclePreviewList->AddSlot().AutoHeight().Padding(0, 0, 0, 5)
	[
		SNew(STextBlock)
		.Text(FText::FromString(FString::Printf(TEXT("Reciclando %d item(s):"), Inventory->RecycleSlotIndices.Num())))
		.Font(FCoreStyle::GetDefaultFontStyle("Bold", 12))
	];

	TArray<FRecycleReward> Rewards = Inventory->GetRecyclePreview();
	for (const FRecycleReward& Reward : Rewards)
	{
		RecyclePreviewList->AddSlot().AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString(FString::Printf(TEXT("  -> %s x%d"), *Reward.ItemName, Reward.Count)))
			.Font(FCoreStyle::GetDefaultFontStyle("Regular", 12))
		];
	}

	RecyclePreviewList->AddSlot().AutoHeight().Padding(0, 5, 0, 0)
	[
		SNew(SButton)
		.Text(FText::FromString(TEXT("Confirmar Reciclagem")))
		.OnClicked(this, &SMistLandInventory::OnExecuteRecycleClicked)
	];
}

FReply SMistLandInventory::OnCloseClicked()
{
	return FReply::Handled();
}

FReply SMistLandInventory::OnTabClicked(EItemTab Tab)
{
	CurrentTab = Tab;
	Refresh();
	return FReply::Handled();
}

FReply SMistLandInventory::OnUseClicked(int32 SlotIndex)
{
	if (Inventory)
	{
		Inventory->UseItem(SlotIndex);
		Refresh();
	}
	return FReply::Handled();
}

FReply SMistLandInventory::OnMoveToBackpackClicked(int32 SlotIndex)
{
	if (Inventory)
	{
		Inventory->MoveBagToStorage(SlotIndex);
		Refresh();
	}
	return FReply::Handled();
}

FReply SMistLandInventory::OnMoveToInventoryClicked(int32 SlotIndex)
{
	if (Inventory)
	{
		Inventory->MoveStorageToBag(SlotIndex);
		Refresh();
	}
	return FReply::Handled();
}

FReply SMistLandInventory::OnRecycleModeClicked()
{
	bRecycleMode = !bRecycleMode;
	if (!bRecycleMode && Inventory)
	{
		Inventory->ClearRecycleList();
	}
	Refresh();
	return FReply::Handled();
}

FReply SMistLandInventory::OnAddToRecycleClicked(int32 SlotIndex)
{
	if (Inventory)
	{
		if (Inventory->RecycleSlotIndices.Contains(SlotIndex))
		{
			Inventory->RemoveFromRecycle(SlotIndex);
		}
		else
		{
			Inventory->AddToRecycle(SlotIndex);
		}
		Refresh();
	}
	return FReply::Handled();
}

FReply SMistLandInventory::OnExecuteRecycleClicked()
{
	if (Inventory)
	{
		Inventory->ExecuteRecycle();
		bRecycleMode = false;
		Refresh();
	}
	return FReply::Handled();
}
