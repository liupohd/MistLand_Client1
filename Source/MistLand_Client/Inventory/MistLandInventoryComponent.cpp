#include "MistLandInventoryComponent.h"
#include "Net/UnrealNetwork.h"

UMistLandInventoryComponent::UMistLandInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);

	BagSlots.SetNum(DefaultBagSlots);
	StorageSlots.SetNum(DefaultStorageSlots);
	EquipmentSlots.SetNum(EquipmentSlotCount);
}

void UMistLandInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UMistLandInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UMistLandInventoryComponent, BagSlots);
	DOREPLIFETIME(UMistLandInventoryComponent, StorageSlots);
	DOREPLIFETIME(UMistLandInventoryComponent, EquipmentSlots);
	DOREPLIFETIME(UMistLandInventoryComponent, Gold);
	DOREPLIFETIME(UMistLandInventoryComponent, GoldBind);
	DOREPLIFETIME(UMistLandInventoryComponent, Coin);
	DOREPLIFETIME(UMistLandInventoryComponent, CoinBind);
}

bool UMistLandInventoryComponent::AddToBag(int32 ItemId, int32 Count, bool bBind, EItemType Type, const FString& Name)
{
	if (ItemId <= 0 || Count <= 0) return false;

	int32 StackSlot = FindStackableSlot(ItemId, bBind);
	if (StackSlot >= 0)
	{
		BagSlots[StackSlot].Count += Count;
		OnInventoryChanged.Broadcast();
		return true;
	}

	int32 EmptySlot = FindEmptyBagSlot();
	if (EmptySlot < 0) return false;

	BagSlots[EmptySlot].ItemId = ItemId;
	BagSlots[EmptySlot].Count = Count;
	BagSlots[EmptySlot].bBind = bBind;
	BagSlots[EmptySlot].ItemType = Type;
	BagSlots[EmptySlot].ItemName = Name.IsEmpty() ? FString::Printf(TEXT("Item %d"), ItemId) : Name;
	OnInventoryChanged.Broadcast();
	return true;
}

bool UMistLandInventoryComponent::RemoveFromBag(int32 SlotIndex, int32 Count)
{
	if (!BagSlots.IsValidIndex(SlotIndex)) return false;
	if (BagSlots[SlotIndex].IsEmpty()) return false;
	if (BagSlots[SlotIndex].Count < Count) return false;

	BagSlots[SlotIndex].Count -= Count;
	if (BagSlots[SlotIndex].Count <= 0)
	{
		BagSlots[SlotIndex] = FInventoryItem();
	}
	OnInventoryChanged.Broadcast();
	return true;
}

bool UMistLandInventoryComponent::UseItem(int32 SlotIndex)
{
	if (!BagSlots.IsValidIndex(SlotIndex)) return false;
	if (BagSlots[SlotIndex].IsEmpty()) return false;

	const FInventoryItem& Item = BagSlots[SlotIndex];
	
	// Basic use logic - can be expanded per item type
	switch (Item.ItemType)
	{
	case EItemType::Consumable:
		UE_LOG(LogTemp, Log, TEXT("Used consumable: %s"), *Item.ItemName);
		RemoveFromBag(SlotIndex, 1);
		return true;
	case EItemType::Equipment:
		UE_LOG(LogTemp, Log, TEXT("Equipped: %s"), *Item.ItemName);
		// TODO: find proper equipment slot
		return EquipItem(SlotIndex, 0);
	default:
		UE_LOG(LogTemp, Log, TEXT("Cannot use item: %s"), *Item.ItemName);
		return false;
	}
}

bool UMistLandInventoryComponent::MoveBagToStorage(int32 BagIndex)
{
	if (!BagSlots.IsValidIndex(BagIndex)) return false;
	if (BagSlots[BagIndex].IsEmpty()) return false;

	int32 EmptyStorage = -1;
	for (int32 i = 0; i < StorageSlots.Num(); ++i)
	{
		if (StorageSlots[i].IsEmpty())
		{
			EmptyStorage = i;
			break;
		}
	}
	if (EmptyStorage < 0) return false;

	StorageSlots[EmptyStorage] = BagSlots[BagIndex];
	BagSlots[BagIndex] = FInventoryItem();
	OnInventoryChanged.Broadcast();
	return true;
}

bool UMistLandInventoryComponent::MoveStorageToBag(int32 StorageIndex)
{
	if (!StorageSlots.IsValidIndex(StorageIndex)) return false;
	if (StorageSlots[StorageIndex].IsEmpty()) return false;

	int32 EmptyBag = FindEmptyBagSlot();
	if (EmptyBag < 0) return false;

	BagSlots[EmptyBag] = StorageSlots[StorageIndex];
	StorageSlots[StorageIndex] = FInventoryItem();
	OnInventoryChanged.Broadcast();
	return true;
}

bool UMistLandInventoryComponent::EquipItem(int32 BagIndex, int32 EquipSlot)
{
	if (!BagSlots.IsValidIndex(BagIndex)) return false;
	if (!EquipmentSlots.IsValidIndex(EquipSlot)) return false;
	if (BagSlots[BagIndex].IsEmpty()) return false;

	if (!EquipmentSlots[EquipSlot].IsEmpty())
	{
		FInventoryItem Temp = EquipmentSlots[EquipSlot];
		EquipmentSlots[EquipSlot] = BagSlots[BagIndex];
		BagSlots[BagIndex] = Temp;
	}
	else
	{
		EquipmentSlots[EquipSlot] = BagSlots[BagIndex];
		BagSlots[BagIndex] = FInventoryItem();
	}
	OnInventoryChanged.Broadcast();
	return true;
}

bool UMistLandInventoryComponent::UnequipItem(int32 EquipSlot)
{
	if (!EquipmentSlots.IsValidIndex(EquipSlot)) return false;
	if (EquipmentSlots[EquipSlot].IsEmpty()) return false;

	int32 EmptyBag = FindEmptyBagSlot();
	if (EmptyBag < 0) return false;

	BagSlots[EmptyBag] = EquipmentSlots[EquipSlot];
	EquipmentSlots[EquipSlot] = FInventoryItem();
	OnInventoryChanged.Broadcast();
	return true;
}

TArray<FInventoryItem> UMistLandInventoryComponent::GetItemsByTab(EItemTab Tab) const
{
	TArray<FInventoryItem> Result;
	for (const FInventoryItem& Item : BagSlots)
	{
		if (Item.IsEmpty()) continue;

		switch (Tab)
		{
		case EItemTab::All:
			Result.Add(Item);
			break;
		case EItemTab::Equipment:
			if (Item.ItemType == EItemType::Equipment) Result.Add(Item);
			break;
		case EItemTab::Consumable:
			if (Item.ItemType == EItemType::Consumable) Result.Add(Item);
			break;
		case EItemTab::Material:
			if (Item.ItemType == EItemType::Material) Result.Add(Item);
			break;
		}
	}
	return Result;
}

int32 UMistLandInventoryComponent::FindEmptyBagSlot() const
{
	for (int32 i = 0; i < BagSlots.Num(); ++i)
	{
		if (BagSlots[i].IsEmpty()) return i;
	}
	return -1;
}

int32 UMistLandInventoryComponent::FindStackableSlot(int32 ItemId, bool bBind) const
{
	for (int32 i = 0; i < BagSlots.Num(); ++i)
	{
		if (BagSlots[i].ItemId == ItemId && BagSlots[i].bBind == bBind && BagSlots[i].Count > 0)
		{
			return i;
		}
	}
	return -1;
}

FInventoryItem UMistLandInventoryComponent::GetItem(int32 SlotIndex) const
{
	if (BagSlots.IsValidIndex(SlotIndex))
	{
		return BagSlots[SlotIndex];
	}
	return FInventoryItem();
}
