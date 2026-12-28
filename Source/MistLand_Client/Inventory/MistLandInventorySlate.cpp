#include "MistLandInventorySlate.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SToolTip.h"

static TSharedRef<SToolTip> MakeItemTooltip(const FInventoryItem& Item)
{
	FString TooltipText = FString::Printf(TEXT("%s\n"), *Item.ItemName);
	TooltipText += FString::Printf(TEXT("ID: %d\n"), Item.ItemId);
	TooltipText += FString::Printf(TEXT("Qtd: %d\n"), Item.Count);
	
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
		+ SOverlay::Slot()
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Center)
		.Padding(20, 0, 0, 0)
		[
			SNew(SBox).WidthOverride(400).HeightOverride(650)
			[
				SNew(SBorder)
				.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.Padding(15)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("MOCHILA")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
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
		+ SOverlay::Slot()
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(SBox).WidthOverride(300).HeightOverride(500)
			[
				SNew(SBorder)
				.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.Padding(15)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("EQUIPADOS")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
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
		+ SOverlay::Slot()
		.HAlign(HAlign_Right)
		.VAlign(VAlign_Center)
		.Padding(0, 0, 20, 0)
		[
			SNew(SBox).WidthOverride(520).HeightOverride(750)
			[
				SNew(SBorder)
				.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
				.Padding(15)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("INVENTARIO")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 20))
						.Justification(ETextJustify::Center)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 5)
					[
						SAssignNew(GoldText, STextBlock)
						.Text(FText::FromString(TEXT("Gold: 0")))
						.Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
					]
					// Type tabs
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 5)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().FillWidth(1).Padding(2)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Todos"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::All)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(2)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Equip"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Equipment)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(2)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Consum"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Consumable)
						]
						+ SHorizontalBox::Slot().FillWidth(1).Padding(2)
						[
							SNew(SButton).Text(FText::FromString(TEXT("Mat"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Material)
						]
					]
					// Color filter
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 8)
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
					+ SVerticalBox::Slot().FillHeight(1).Padding(0, 0, 0, 8)
					[
						SNew(SBorder).Padding(5)
						[
							SAssignNew(InventoryList, SVerticalBox)
						]
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 5)
					[
						SNew(SBorder).Padding(3)
						[
							SAssignNew(RecyclePreviewList, SVerticalBox)
						]
					]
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

void SMistLandInventory::Refresh()
{
	if (!Inventory) return;

	if (GoldText.IsValid())
	{
		GoldText->SetText(FText::FromString(FString::Printf(TEXT("Gold: %lld | Coin: %lld"), Inventory->Gold, Inventory->Coin)));
	}

	RebuildInventoryList();
	RebuildBackpackList();
	RebuildEquippedList();
	RebuildRecyclePreview();
}

void SMistLandInventory::RebuildEquippedList()
{
	if (!EquippedList.IsValid() || !Inventory) return;

	EquippedList->ClearChildren();

	TArray<EEquipSlot> Slots = {
		EEquipSlot::Weapon,
		EEquipSlot::OffHand,
		EEquipSlot::Helmet,
		EEquipSlot::Chest,
		EEquipSlot::Gloves,
		EEquipSlot::Legs,
		EEquipSlot::Boots,
		EEquipSlot::Ring1,
		EEquipSlot::Ring2,
		EEquipSlot::Necklace,
		EEquipSlot::Cape
	};

	for (EEquipSlot Slot : Slots)
	{
		FInventoryItem Item = Inventory->GetEquippedItem(Slot);
		FString SlotName = UMistLandInventoryComponent::GetSlotName(Slot);
		FString DisplayText;
		FLinearColor TextColor = FLinearColor::White;

		if (Item.IsValid())
		{
			FString WeaponMark = Item.IsWeapon() ? TEXT(" [V]") : TEXT("");
			DisplayText = FString::Printf(TEXT("%s: %s%s"), *SlotName, *Item.ItemName, *WeaponMark);
			TextColor = UMistLandInventoryComponent::GetColorValue(Item.Color);
		}
		else
		{
			DisplayText = FString::Printf(TEXT("%s: (vazio)"), *SlotName);
			TextColor = FLinearColor(0.5f, 0.5f, 0.5f);
		}

		TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1)
			[
				SNew(STextBlock)
				.Text(FText::FromString(DisplayText))
				.Font(FCoreStyle::GetDefaultFontStyle("Regular", 13))
				.ColorAndOpacity(TextColor)
			];

		if (Item.IsValid())
		{
			Row->AddSlot().AutoWidth().Padding(5, 0, 0, 0)
			[
				SNew(SButton)
				.Text(FText::FromString(TEXT("X")))
				.OnClicked(this, &SMistLandInventory::OnUnequipClicked, Slot)
			];
		}

		TSharedRef<SWidget> SlotWidget = SNew(SBorder)
			.Padding(2)
			.ToolTip(Item.IsValid() ? MakeItemTooltip(Item) : TSharedPtr<SToolTip>())
			[
				Row
			];

		EquippedList->AddSlot().AutoHeight().Padding(2)
		[
			SlotWidget
		];
	}
}

void SMistLandInventory::RebuildInventoryList()
{
	if (!InventoryList.IsValid() || !Inventory) return;

	InventoryList->ClearChildren();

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

		bool bInRecycle = Inventory->RecycleSlotIndices.Contains(i);
		FString BindStr = Item.bBind ? TEXT(" [B]") : TEXT("");
		FString RecyclStr = Item.CanRecycle() ? TEXT(" [R]") : TEXT("");
		FString SelectedStr = bInRecycle ? TEXT(" *") : TEXT("");
		FString Text = FString::Printf(TEXT("%s x%d%s%s%s"), *Item.ItemName, Item.Count, *BindStr, *RecyclStr, *SelectedStr);
		FLinearColor TextColor = UMistLandInventoryComponent::GetColorValue(Item.Color);

		TSharedRef<SHorizontalBox> Row = SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1)
			[
				SNew(SBorder)
				.Padding(4)
				.ToolTip(MakeItemTooltip(Item))
				[
					SNew(STextBlock)
					.Text(FText::FromString(Text))
					.Font(FCoreStyle::GetDefaultFontStyle("Regular", 13))
					.ColorAndOpacity(TextColor)
				]
			];

		if (bRecycleMode && Item.CanRecycle())
		{
			Row->AddSlot().AutoWidth().Padding(3, 0, 0, 0)
			[
				SNew(SButton).Text(FText::FromString(TEXT("+"))).OnClicked(this, &SMistLandInventory::OnAddToRecycleClicked, i)
			];
		}
		else
		{
			Row->AddSlot().AutoWidth().Padding(3, 0, 0, 0)
			[
				SNew(SButton).Text(FText::FromString(TEXT("Usar"))).OnClicked(this, &SMistLandInventory::OnUseClicked, i)
			];
		}

		Row->AddSlot().AutoWidth().Padding(3, 0, 0, 0)
		[
			SNew(SButton).Text(FText::FromString(TEXT("->"))).OnClicked(this, &SMistLandInventory::OnMoveToBackpackClicked, i)
		];

		InventoryList->AddSlot().AutoHeight().Padding(2)
		[
			Row
		];
	}

	if (InventoryList->NumSlots() == 0)
	{
		InventoryList->AddSlot().AutoHeight()
		[
			SNew(STextBlock).Text(FText::FromString(TEXT("(Vazio)"))).Font(FCoreStyle::GetDefaultFontStyle("Regular", 13))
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
		FLinearColor TextColor = UMistLandInventoryComponent::GetColorValue(Item.Color);

		BackpackList->AddSlot().AutoHeight().Padding(2)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1)
			[
				SNew(SBorder)
				.Padding(4)
				.ToolTip(MakeItemTooltip(Item))
				[
					SNew(STextBlock)
					.Text(FText::FromString(Text))
					.Font(FCoreStyle::GetDefaultFontStyle("Regular", 13))
					.ColorAndOpacity(TextColor)
				]
			]
			+ SHorizontalBox::Slot().AutoWidth().Padding(3, 0, 0, 0)
			[
				SNew(SButton).Text(FText::FromString(TEXT("<-"))).OnClicked(this, &SMistLandInventory::OnMoveToInventoryClicked, i)
			]
		];
	}

	if (BackpackList->NumSlots() == 0)
	{
		BackpackList->AddSlot().AutoHeight()
		[
			SNew(STextBlock).Text(FText::FromString(TEXT("(Vazia)"))).Font(FCoreStyle::GetDefaultFontStyle("Regular", 13))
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
			.Text(FText::FromString(bRecycleMode ? TEXT("Selecione itens [R]") : TEXT("")))
			.Font(FCoreStyle::GetDefaultFontStyle("Italic", 12))
		];
		return;
	}

	RecyclePreviewList->AddSlot().AutoHeight().Padding(0, 0, 0, 3)
	[
		SNew(STextBlock)
		.Text(FText::FromString(FString::Printf(TEXT("Reciclando %d:"), Inventory->RecycleSlotIndices.Num())))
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

	RecyclePreviewList->AddSlot().AutoHeight().Padding(0, 3, 0, 0)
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
