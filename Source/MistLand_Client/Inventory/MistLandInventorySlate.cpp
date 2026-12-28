#include "MistLandInventorySlate.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SGridPanel.h"
#include "Widgets/SToolTip.h"

static TSharedRef<SToolTip> MakeItemTooltip(const FInventoryItem& Item)
{
	FString TooltipText = FString::Printf(TEXT("%s\n"), *Item.ItemName);
	TooltipText += FString::Printf(TEXT("ID: %d\n"), Item.ItemId);
	TooltipText += FString::Printf(TEXT("Qtd: %d/%d\n"), Item.Count, Item.StackLimit);
	
	if (Item.Color != EItemColor::None)
	{
		TooltipText += FString::Printf(TEXT("Raridade: %s\n"), *UMistLandInventoryComponent::GetColorName(Item.Color));
	}
	
	if (Item.bBind)
	{
		TooltipText += TEXT("Bound\n");
	}
	
	switch (Item.ItemType)
	{
	case EItemType::Equipment:
		TooltipText += FString::Printf(TEXT("Tipo: Equipamento\nSlot: %s"), *UMistLandInventoryComponent::GetSlotName(Item.EquipSlot));
		if (Item.IsWeapon())
		{
			TooltipText += TEXT(" [VISUAL]");
		}
		break;
	case EItemType::Consumable:
		TooltipText += TEXT("Tipo: Consumivel");
		break;
	case EItemType::Material:
		TooltipText += TEXT("Tipo: Material");
		break;
	default:
		TooltipText += TEXT("Tipo: Outro");
		break;
	}
	
	if (Item.CanRecycle())
	{
		TooltipText += FString::Printf(TEXT("\nRecicla: x%d"), Item.RecyclGet);
	}

	return SNew(SToolTip)
	[
		SNew(SBorder)
		.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
		.Padding(8)
		[
			SNew(STextBlock)
			.Text(FText::FromString(TooltipText))
			.Font(FCoreStyle::GetDefaultFontStyle("Regular", 12))
		]
	];
}

void SMistLandInventory::Construct(const FArguments& InArgs)
{
	Inventory = InArgs._Inventory;

	ChildSlot
	[
		SNew(SOverlay)
		// Mochila (esquerda)
		+ SOverlay::Slot()
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Center)
		.Padding(20, 0, 0, 0)
		[
			SNew(SBox).WidthOverride(380).HeightOverride(600)
			[
				SNew(SBorder)
				.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.Padding(10)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("MOCHILA")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
						.Justification(ETextJustify::Center)
					]
					+ SVerticalBox::Slot().FillHeight(1)
					[
						SNew(SBorder).Padding(5)
						[
							SAssignNew(BackpackList, SVerticalBox)
						]
					]
				]
			]
		]
		// Equipados (centro)
		+ SOverlay::Slot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(280).HeightOverride(480)
			[
				SNew(SBorder)
				.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.Padding(10)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("EQUIPADOS")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 16))
						.Justification(ETextJustify::Center)
					]
					+ SVerticalBox::Slot().FillHeight(1)
					[
						SNew(SBorder).Padding(5)
						[
							SAssignNew(EquippedList, SVerticalBox)
						]
					]
				]
			]
		]
		// Inventario (direita) - GRID
		+ SOverlay::Slot()
		.HAlign(HAlign_Right)
		.VAlign(VAlign_Center)
		.Padding(0, 0, 20, 0)
		[
			SNew(SBox).WidthOverride(480).HeightOverride(700)
			[
				SNew(SBorder)
				.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.Padding(10)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("INVENTARIO")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
						.Justification(ETextJustify::Center)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 5)
					[
						SAssignNew(GoldText, STextBlock)
						.Text(FText::FromString(TEXT("Gold: 0")))
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 12))
					]
					// Type tabs
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 4)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1).Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Todos"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::All)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Equip"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Equipment)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Consum"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Consumable)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Mat"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Material)
						]
					]
					// Color filter
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 6)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("All"))).OnClicked(this, &SMistLandInventory::OnColorFilterClicked, EItemColor::None)
						]
						+ SHorizontalBox::Slot().AutoWidth().Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("V"))).OnClicked(this, &SMistLandInventory::OnColorFilterClicked, EItemColor::Green)
						]
						+ SHorizontalBox::Slot().AutoWidth().Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("A"))).OnClicked(this, &SMistLandInventory::OnColorFilterClicked, EItemColor::Blue)
						]
						+ SHorizontalBox::Slot().AutoWidth().Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("R"))).OnClicked(this, &SMistLandInventory::OnColorFilterClicked, EItemColor::Purple)
						]
						+ SHorizontalBox::Slot().AutoWidth().Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("L"))).OnClicked(this, &SMistLandInventory::OnColorFilterClicked, EItemColor::Orange)
						]
						+ SHorizontalBox::Slot().AutoWidth().Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Vm"))).OnClicked(this, &SMistLandInventory::OnColorFilterClicked, EItemColor::Red)
						]
						+ SHorizontalBox::Slot().AutoWidth().Padding(1)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Rs"))).OnClicked(this, &SMistLandInventory::OnColorFilterClicked, EItemColor::Pink)
						]
					]
					// GRID
					+ SVerticalBox::Slot().FillHeight(1).Padding(0, 0, 0, 6)
					[
						SNew(SBorder).Padding(3)
						[
							SAssignNew(InventoryList, SVerticalBox)
						]
					]
					// Recycle preview
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 4)
					[
						SNew(SBorder).Padding(2)
						[
							SAssignNew(RecyclePreviewList, SVerticalBox)
						]
					]
					// Buttons
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1).Padding(2)
						[
							SNew(SButton)
							.Text(FText::FromString(TEXT("Reciclar")))
							.OnClicked(this, &SMistLandInventory::OnRecycleModeClicked)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(2)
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

TSharedRef<SWidget> SMistLandInventory::CreateSlotWidget(const FInventoryItem& Item, int32 SlotIndex, bool bIsBackpack)
{
	FLinearColor BorderColor = FLinearColor(0.15f, 0.15f, 0.15f, 0.9f);
	FLinearColor TextColor = FLinearColor::White;
	FString DisplayText = TEXT("");
	
	if (Item.IsValid())
	{
		BorderColor = UMistLandInventoryComponent::GetColorValue(Item.Color);
		BorderColor.A = 0.8f;
		TextColor = FLinearColor::White;
		
		// Short name for slot
		FString ShortName = Item.ItemName.Left(6);
		if (Item.ItemName.Len() > 6) ShortName += TEXT("..");
		DisplayText = FString::Printf(TEXT("%s\nx%d"), *ShortName, Item.Count);
	}

	TSharedRef<SButton> SlotButton = SNew(SButton)
		.ButtonStyle(FAppStyle::Get(), "NoBorder")
		.OnClicked(this, &SMistLandInventory::OnSlotClicked, SlotIndex)
		.ToolTip(Item.IsValid() ? MakeItemTooltip(Item) : TSharedPtr<SToolTip>())
		[
			SNew(SBox)
			.WidthOverride(SlotSize)
			.HeightOverride(SlotSize)
			[
				SNew(SBorder)
				.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.BorderBackgroundColor(BorderColor)
				.Padding(2)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().FillHeight(1).HAlign(HAlign_Center).VAlign(VAlign_Center)
					[
						SNew(STextBlock)
						.Text(FText::FromString(DisplayText))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 9))
						.ColorAndOpacity(TextColor)
						.Justification(ETextJustify::Center)
					]
				]
			]
		];

	return SlotButton;
}

void SMistLandInventory::Refresh()
{
	if (!Inventory) return;

	if (GoldText.IsValid())
	{
		GoldText->SetText(FText::FromString(FString::Printf(TEXT("Gold: %lld | Coin: %lld"), Inventory->Gold, Inventory->Coin)));
	}

	RebuildInventoryGrid();
	RebuildBackpackList();
	RebuildEquippedList();
	RebuildRecyclePreview();
}

void SMistLandInventory::RebuildInventoryGrid()
{
	if (!InventoryList.IsValid() || !Inventory) return;

	InventoryList->ClearChildren();

	// Collect filtered items
	TArray<TPair<int32, FInventoryItem>> FilteredItems;
	for (int32 i = 0; i < Inventory->BagSlots.Num(); ++i)
	{
		const FInventoryItem& Item = Inventory->BagSlots[i];
		if (!Item.IsValid()) continue;

		// Type filter
		bool bShowType = false;
		switch (CurrentTab)
		{
		case EItemTab::All: bShowType = true; break;
		case EItemTab::Equipment: bShowType = Item.ItemType == EItemType::Equipment; break;
		case EItemTab::Consumable: bShowType = Item.ItemType == EItemType::Consumable; break;
		case EItemTab::Material: bShowType = Item.ItemType == EItemType::Material; break;
		}
		if (!bShowType) continue;

		// Color filter
		if (CurrentColorFilter != EItemColor::None && Item.Color != CurrentColorFilter) continue;

		FilteredItems.Add(TPair<int32, FInventoryItem>(i, Item));
	}

	// Build grid rows
	int32 RowCount = FMath::CeilToInt((float)FilteredItems.Num() / GridColumns);
	if (RowCount == 0) RowCount = 1;

	for (int32 Row = 0; Row < RowCount; ++Row)
	{
		TSharedRef<SHorizontalBox> RowBox = SNew(SHorizontalBox);

		for (int32 Col = 0; Col < GridColumns; ++Col)
		{
			int32 Index = Row * GridColumns + Col;
			if (Index < FilteredItems.Num())
			{
				RowBox->AddSlot().AutoWidth().Padding(2)
				[
					CreateSlotWidget(FilteredItems[Index].Value, FilteredItems[Index].Key)
				];
			}
			else
			{
				// Empty slot
				RowBox->AddSlot().AutoWidth().Padding(2)
				[
					SNew(SBox).WidthOverride(SlotSize).HeightOverride(SlotSize)
					[
						SNew(SBorder)
						.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
						.BorderBackgroundColor(FLinearColor(0.1f, 0.1f, 0.1f, 0.5f))
					]
				];
			}
		}

		InventoryList->AddSlot().AutoHeight().Padding(0, 1)
		[
			RowBox
		];
	}
}

void SMistLandInventory::RebuildEquippedList()
{
	if (!EquippedList.IsValid() || !Inventory) return;

	EquippedList->ClearChildren();

	TArray<EEquipSlot> Slots = {
		EEquipSlot::Weapon, EEquipSlot::OffHand, EEquipSlot::Helmet,
		EEquipSlot::Chest, EEquipSlot::Gloves, EEquipSlot::Legs,
		EEquipSlot::Boots, EEquipSlot::Ring1, EEquipSlot::Ring2,
		EEquipSlot::Necklace, EEquipSlot::Cape
	};

	for (EEquipSlot Slot : Slots)
	{
		FInventoryItem Item = Inventory->GetEquippedItem(Slot);
		FString SlotName = UMistLandInventoryComponent::GetSlotName(Slot);
		FString DisplayText;
		FLinearColor TextColor = FLinearColor(0.5f, 0.5f, 0.5f);

		if (Item.IsValid())
		{
			FString WeaponMark = Item.IsWeapon() ? TEXT(" [V]") : TEXT("");
			DisplayText = FString::Printf(TEXT("%s: %s%s"), *SlotName, *Item.ItemName.Left(12), *WeaponMark);
			TextColor = UMistLandInventoryComponent::GetColorValue(Item.Color);
		}
		else
		{
			DisplayText = FString::Printf(TEXT("%s: ---"), *SlotName);
		}

		TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1)
			[
				SNew(STextBlock)
				.Text(FText::FromString(DisplayText))
				.Font(FCoreStyle::GetDefaultFontStyle("Regular", 11))
				.ColorAndOpacity(TextColor)
			];

		if (Item.IsValid())
		{
			Row->AddSlot().AutoWidth().Padding(3, 0, 0, 0)
			[
				SNew(SButton)
				.Text(FText::FromString(TEXT("X")))
				.OnClicked(this, &SMistLandInventory::OnUnequipClicked, Slot)
			];
		}

		EquippedList->AddSlot().AutoHeight().Padding(1)
		[
			Row
		];
	}
}

void SMistLandInventory::RebuildBackpackList()
{
	if (!BackpackList.IsValid() || !Inventory) return;

	BackpackList->ClearChildren();

	// Grid for backpack too
	TArray<TPair<int32, FInventoryItem>> Items;
	for (int32 i = 0; i < Inventory->StorageSlots.Num(); ++i)
	{
		if (Inventory->StorageSlots[i].IsValid())
		{
			Items.Add(TPair<int32, FInventoryItem>(i, Inventory->StorageSlots[i]));
		}
	}

	int32 RowCount = FMath::CeilToInt((float)Items.Num() / GridColumns);
	if (RowCount == 0) RowCount = 1;

	for (int32 Row = 0; Row < RowCount; ++Row)
	{
		TSharedRef<SHorizontalBox> RowBox = SNew(SHorizontalBox);

		for (int32 Col = 0; Col < GridColumns; ++Col)
		{
			int32 Index = Row * GridColumns + Col;
			if (Index < Items.Num())
			{
				RowBox->AddSlot().AutoWidth().Padding(2)
				[
					CreateSlotWidget(Items[Index].Value, Items[Index].Key, true)
				];
			}
			else
			{
				RowBox->AddSlot().AutoWidth().Padding(2)
				[
					SNew(SBox).WidthOverride(SlotSize).HeightOverride(SlotSize)
					[
						SNew(SBorder)
						.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
						.BorderBackgroundColor(FLinearColor(0.1f, 0.1f, 0.1f, 0.5f))
					]
				];
			}
		}

		BackpackList->AddSlot().AutoHeight().Padding(0, 1)
		[
			RowBox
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
			.Text(FText::FromString(bRecycleMode ? TEXT("Selecione itens") : TEXT("")))
			.Font(FCoreStyle::GetDefaultFontStyle("Italic", 10))
		];
		return;
	}

	RecyclePreviewList->AddSlot().AutoHeight().Padding(0, 0, 0, 2)
	[
		SNew(STextBlock)
		.Text(FText::FromString(FString::Printf(TEXT("Reciclando %d:"), Inventory->RecycleSlotIndices.Num())))
		.Font(FCoreStyle::GetDefaultFontStyle("Bold", 10))
	];

	TArray<FRecycleReward> Rewards = Inventory->GetRecyclePreview();
	for (const FRecycleReward& Reward : Rewards)
	{
		RecyclePreviewList->AddSlot().AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString(FString::Printf(TEXT("-> %s x%d"), *Reward.ItemName, Reward.Count)))
			.Font(FCoreStyle::GetDefaultFontStyle("Regular", 10))
		];
	}

	RecyclePreviewList->AddSlot().AutoHeight().Padding(0, 2, 0, 0)
	[
		SNew(SButton)
		.Text(FText::FromString(TEXT("Confirmar")))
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

FReply SMistLandInventory::OnColorFilterClicked(EItemColor Color)
{
	CurrentColorFilter = Color;
	Refresh();
	return FReply::Handled();
}

FReply SMistLandInventory::OnSlotClicked(int32 SlotIndex)
{
	if (!Inventory) return FReply::Handled();

	if (bRecycleMode)
	{
		if (Inventory->RecycleSlotIndices.Contains(SlotIndex))
		{
			Inventory->RemoveFromRecycle(SlotIndex);
		}
		else
		{
			Inventory->AddToRecycle(SlotIndex);
		}
	}
	else
	{
		Inventory->UseItem(SlotIndex);
	}
	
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

FReply SMistLandInventory::OnUnequipClicked(EEquipSlot Slot)
{
	if (Inventory)
	{
		Inventory->UnequipItem(Slot);
		Refresh();
	}
	return FReply::Handled();
}
