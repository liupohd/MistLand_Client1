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
		SNew(SBox)
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
			SNew(SBorder)
			.BorderImage(FAppStyle::Get().GetBrush("ToolPanel.GroupBorder"))
			.Padding(20)
			[
				SNew(SBox)
				.WidthOverride(450)
				.HeightOverride(550)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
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
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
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
							SNew(SButton).Text(FText::FromString(TEXT("Material"))).OnClicked(this, &SMistLandInventory::OnTabClicked, EItemTab::Material)
						]
					]
					+ SVerticalBox::Slot().FillHeight(1).Padding(0, 0, 0, 10)
					[
						SNew(SBorder)
						.Padding(5)
						[
							SAssignNew(ItemList, SVerticalBox)
						]
					]
					+ SVerticalBox::Slot().AutoHeight()
					[
						SNew(SButton)
						.Text(FText::FromString(TEXT("Fechar")))
						.OnClicked(this, &SMistLandInventory::OnCloseClicked)
						.HAlign(HAlign_Center)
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

	RebuildList();
}

void SMistLandInventory::RebuildList()
{
	if (!ItemList.IsValid() || !Inventory) return;

	ItemList->ClearChildren();

	TArray<FInventoryItem> Items = Inventory->GetItemsByTab(CurrentTab);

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

		FString BindStr = Item.bBind ? TEXT(" [Bind]") : TEXT("");
		FString Text = FString::Printf(TEXT("%s  x%d%s"), *Item.ItemName, Item.Count, *BindStr);

		ItemList->AddSlot().AutoHeight().Padding(2)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(1)
			[
				SNew(SBorder).Padding(5)
				[
					SNew(STextBlock).Text(FText::FromString(Text))
				]
			]
			+ SHorizontalBox::Slot().AutoWidth().Padding(5, 0, 0, 0)
			[
				SNew(SButton)
				.Text(FText::FromString(TEXT("Usar")))
				.OnClicked(this, &SMistLandInventory::OnUseClicked, i)
			]
		];
	}

	if (ItemList->NumSlots() == 0)
	{
		ItemList->AddSlot().AutoHeight()
		[
			SNew(STextBlock).Text(FText::FromString(TEXT("(Vazio)")))
		];
	}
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
