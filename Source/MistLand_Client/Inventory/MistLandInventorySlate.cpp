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
				.WidthOverride(400)
				.HeightOverride(500)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("INVENTARIO")))
						.Font(FCoreStyle::GetDefaultFontStyle("Bold", 18))
						.Justification(ETextJustify::Center)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 10)
					[
						SAssignNew(GoldText, STextBlock)
						.Text(FText::FromString(TEXT("Gold: 0")))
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

	for (int32 i = 0; i < Inventory->BagSlots.Num(); ++i)
	{
		const FInventoryItem& Item = Inventory->BagSlots[i];
		if (!Item.IsValid()) continue;

		FString BindStr = Item.bBind ? TEXT(" [Bind]") : TEXT("");
		FString Text = FString::Printf(TEXT("ID:%d  x%d%s"), Item.ItemId, Item.Count, *BindStr);

		ItemList->AddSlot().AutoHeight().Padding(2)
		[
			SNew(SBorder)
			.Padding(5)
			[
				SNew(STextBlock)
				.Text(FText::FromString(Text))
			]
		];
	}

	if (ItemList->NumSlots() == 0)
	{
		ItemList->AddSlot().AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("(Vazio)")))
		];
	}
}

FReply SMistLandInventory::OnCloseClicked()
{
	return FReply::Handled();
}
