#include "MistLandInventoryComponent.h"
#include "Net/UnrealNetwork.h"

UMistLandInventoryComponent::UMistLandInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);

	BagSlots.SetNum(DefaultBagSlots);
	StorageSlots.SetNum(DefaultStorageSlots);
	EquipmentSlots.SetNum(EquipmentSlotCount);
	HotbarSlots.SetNum(HotbarSlotCount);
	for (int32 i = 0; i < HotbarSlotCount; ++i)
	{
		HotbarSlots[i] = -1;
	}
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
	DOREPLIFETIME(UMistLandInventoryComponent, HotbarSlots);
	DOREPLIFETIME(UMistLandInventoryComponent, Gold);
	DOREPLIFETIME(UMistLandInventoryComponent, GoldBind);
	DOREPLIFETIME(UMistLandInventoryComponent, Coin);
	DOREPLIFETIME(UMistLandInventoryComponent, CoinBind);
}

int32 UMistLandInventoryComponent::GetSlotIndex(EEquipSlot Slot) const
{
	return static_cast<int32>(Slot) - 1;
}

FString UMistLandInventoryComponent::GetSlotName(EEquipSlot Slot)
{
	switch (Slot)
	{
	case EEquipSlot::Weapon: return TEXT("Arma");
	case EEquipSlot::OffHand: return TEXT("Secundaria");
	case EEquipSlot::Helmet: return TEXT("Capacete");
	case EEquipSlot::Chest: return TEXT("Peitoral");
	case EEquipSlot::Gloves: return TEXT("Luvas");
	case EEquipSlot::Legs: return TEXT("Calca");
	case EEquipSlot::Boots: return TEXT("Botas");
	case EEquipSlot::Ring1: return TEXT("Anel 1");
	case EEquipSlot::Ring2: return TEXT("Anel 2");
	case EEquipSlot::Necklace: return TEXT("Colar");
	case EEquipSlot::Cape: return TEXT("Capa");
	default: return TEXT("None");
	}
}

FString UMistLandInventoryComponent::GetColorName(EItemColor Color)
{
	switch (Color)
	{
	case EItemColor::Green: return TEXT("Verde");
	case EItemColor::Blue: return TEXT("Azul");
	case EItemColor::Purple: return TEXT("Roxo");
	case EItemColor::Orange: return TEXT("Laranja");
	case EItemColor::Red: return TEXT("Vermelho");
	case EItemColor::Pink: return TEXT("Rosa");
	default: return TEXT("");
	}
}

FLinearColor UMistLandInventoryComponent::GetColorValue(EItemColor Color)
{
	switch (Color)
	{
	case EItemColor::Green: return FLinearColor(0.2f, 0.8f, 0.2f);
	case EItemColor::Blue: return FLinearColor(0.2f, 0.4f, 1.0f);
	case EItemColor::Purple: return FLinearColor(0.6f, 0.2f, 0.8f);
	case EItemColor::Orange: return FLinearColor(1.0f, 0.6f, 0.1f);
	case EItemColor::Red: return FLinearColor(1.0f, 0.2f, 0.2f);
	case EItemColor::Pink: return FLinearColor(1.0f, 0.4f, 0.7f);
	default: return FLinearColor::White;
	}
}

bool UMistLandInventoryComponent::AddToBag(int32 ItemId, int32 Count, bool bBind, EItemType Type, EEquipSlot EquipSlot, EItemColor Color, int32 StackLimit, const FString& Name, int32 RecyclType, int32 RecyclGet)
{
	if (ItemId <= 0 || Count <= 0) return false;

	int32 Remaining = Count;
	bool bAddedAny = false;

	while (Remaining > 0)
	{
		int32 StackSlot = FindStackableSlot(ItemId, bBind, Remaining);
		if (StackSlot >= 0)
		{
			int32 Space = BagSlots[StackSlot].GetStackSpace();
			int32 ToAdd = FMath::Min(Remaining, Space);
			BagSlots[StackSlot].Count += ToAdd;
			Remaining -= ToAdd;
			bAddedAny = true;
		}
		else
		{
			break;
		}
	}

	while (Remaining > 0)
	{
		int32 EmptySlot = FindEmptyBagSlot();
		if (EmptySlot < 0) break;

		int32 ToAdd = FMath::Min(Remaining, StackLimit);
		BagSlots[EmptySlot].ItemId = ItemId;
		BagSlots[EmptySlot].Count = ToAdd;
		BagSlots[EmptySlot].StackLimit = StackLimit;
		BagSlots[EmptySlot].bBind = bBind;
		BagSlots[EmptySlot].ItemType = Type;
		BagSlots[EmptySlot].EquipSlot = EquipSlot;
		BagSlots[EmptySlot].Color = Color;
		BagSlots[EmptySlot].ItemName = Name.IsEmpty() ? FString::Printf(TEXT("Item %d"), ItemId) : Name;
		BagSlots[EmptySlot].RecyclType = RecyclType;
		BagSlots[EmptySlot].RecyclGet = RecyclGet;
		Remaining -= ToAdd;
		bAddedAny = true;
	}

	if (bAddedAny)
	{
		OnInventoryChanged.Broadcast();
	}

	return bAddedAny;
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
	
	switch (Item.ItemType)
	{
	case EItemType::Consumable:
		UE_LOG(LogTemp, Log, TEXT("Used consumable: %s"), *Item.ItemName);
		RemoveFromBag(SlotIndex, 1);
		return true;
	case EItemType::Equipment:
		return EquipItem(SlotIndex);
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

bool UMistLandInventoryComponent::SwapBagSlots(int32 SlotA, int32 SlotB)
{
	if (!BagSlots.IsValidIndex(SlotA) || !BagSlots.IsValidIndex(SlotB)) return false;
	if (SlotA == SlotB) return false;

	FInventoryItem Temp = BagSlots[SlotA];
	BagSlots[SlotA] = BagSlots[SlotB];
	BagSlots[SlotB] = Temp;
	OnInventoryChanged.Broadcast();
	UE_LOG(LogTemp, Log, TEXT("Swapped slots %d and %d"), SlotA, SlotB);
	return true;
}

bool UMistLandInventoryComponent::SplitStack(int32 SlotIndex, int32 Amount)
{
	if (!BagSlots.IsValidIndex(SlotIndex)) return false;
	if (BagSlots[SlotIndex].IsEmpty()) return false;
	if (Amount <= 0 || Amount >= BagSlots[SlotIndex].Count) return false;

	int32 EmptySlot = FindEmptyBagSlot();
	if (EmptySlot < 0) return false;

	BagSlots[EmptySlot] = BagSlots[SlotIndex];
	BagSlots[EmptySlot].Count = Amount;
	BagSlots[SlotIndex].Count -= Amount;
	OnInventoryChanged.Broadcast();
	UE_LOG(LogTemp, Log, TEXT("Split %s: %d -> slot %d"), *BagSlots[SlotIndex].ItemName, Amount, EmptySlot);
	return true;
}

bool UMistLandInventoryComponent::DropItem(int32 SlotIndex, int32 Count)
{
	if (!BagSlots.IsValidIndex(SlotIndex)) return false;
	if (BagSlots[SlotIndex].IsEmpty()) return false;
	if (Count <= 0 || Count > BagSlots[SlotIndex].Count) return false;

	FString ItemName = BagSlots[SlotIndex].ItemName;
	RemoveFromBag(SlotIndex, Count);
	UE_LOG(LogTemp, Warning, TEXT("DROPPED: %s x%d (spawn in world not implemented)"), *ItemName, Count);
	return true;
}

void UMistLandInventoryComponent::SortBag()
{
	BagSlots.Sort([](const FInventoryItem& A, const FInventoryItem& B)
	{
		if (A.IsEmpty() && !B.IsEmpty()) return false;
		if (!A.IsEmpty() && B.IsEmpty()) return true;
		if (A.IsEmpty() && B.IsEmpty()) return false;
		if (A.ItemType != B.ItemType) return (int32)A.ItemType < (int32)B.ItemType;
		if (A.Color != B.Color) return (int32)A.Color > (int32)B.Color;
		return A.ItemName < B.ItemName;
	});
	OnInventoryChanged.Broadcast();
	UE_LOG(LogTemp, Log, TEXT("Bag sorted"));
}

bool UMistLandInventoryComponent::SetHotbarSlot(int32 HotbarIndex, int32 BagSlotIndex)
{
	if (!HotbarSlots.IsValidIndex(HotbarIndex)) return false;
	if (BagSlotIndex >= 0 && !BagSlots.IsValidIndex(BagSlotIndex)) return false;

	HotbarSlots[HotbarIndex] = BagSlotIndex;
	UE_LOG(LogTemp, Log, TEXT("Hotbar %d set to bag slot %d"), HotbarIndex, BagSlotIndex);
	return true;
}

bool UMistLandInventoryComponent::UseHotbarSlot(int32 HotbarIndex)
{
	if (!HotbarSlots.IsValidIndex(HotbarIndex)) return false;
	int32 BagSlot = HotbarSlots[HotbarIndex];
	if (BagSlot < 0) return false;
	return UseItem(BagSlot);
}

bool UMistLandInventoryComponent::EquipItem(int32 BagIndex)
{
	if (!BagSlots.IsValidIndex(BagIndex)) return false;
	if (BagSlots[BagIndex].IsEmpty()) return false;
	if (BagSlots[BagIndex].ItemType != EItemType::Equipment) return false;
	if (BagSlots[BagIndex].EquipSlot == EEquipSlot::None) return false;

	int32 SlotIndex = GetSlotIndex(BagSlots[BagIndex].EquipSlot);
	if (!EquipmentSlots.IsValidIndex(SlotIndex)) return false;

	bool bWasWeapon = !EquipmentSlots[SlotIndex].IsEmpty() && EquipmentSlots[SlotIndex].IsWeapon();

	if (!EquipmentSlots[SlotIndex].IsEmpty())
	{
		FInventoryItem Temp = EquipmentSlots[SlotIndex];
		EquipmentSlots[SlotIndex] = BagSlots[BagIndex];
		BagSlots[BagIndex] = Temp;
	}
	else
	{
		EquipmentSlots[SlotIndex] = BagSlots[BagIndex];
		BagSlots[BagIndex] = FInventoryItem();
	}

	if (EquipmentSlots[SlotIndex].IsWeapon())
	{
		OnWeaponEquipped.Broadcast(EquipmentSlots[SlotIndex]);
		UE_LOG(LogTemp, Log, TEXT("Weapon equipped: %s"), *EquipmentSlots[SlotIndex].ItemName);
	}
	else if (bWasWeapon)
	{
		OnWeaponUnequipped.Broadcast();
	}

	UE_LOG(LogTemp, Log, TEXT("Equipped %s to %s"), *EquipmentSlots[SlotIndex].ItemName, *GetSlotName(EquipmentSlots[SlotIndex].EquipSlot));
	OnInventoryChanged.Broadcast();
	return true;
}

bool UMistLandInventoryComponent::UnequipItem(EEquipSlot Slot)
{
	int32 SlotIndex = GetSlotIndex(Slot);
	if (!EquipmentSlots.IsValidIndex(SlotIndex)) return false;
	if (EquipmentSlots[SlotIndex].IsEmpty()) return false;

	int32 EmptyBag = FindEmptyBagSlot();
	if (EmptyBag < 0) return false;

	bool bWasWeapon = EquipmentSlots[SlotIndex].IsWeapon();

	BagSlots[EmptyBag] = EquipmentSlots[SlotIndex];
	EquipmentSlots[SlotIndex] = FInventoryItem();

	if (bWasWeapon)
	{
		OnWeaponUnequipped.Broadcast();
		UE_LOG(LogTemp, Log, TEXT("Weapon unequipped"));
	}

	OnInventoryChanged.Broadcast();
	return true;
}

FInventoryItem UMistLandInventoryComponent::GetEquippedItem(EEquipSlot Slot) const
{
	int32 SlotIndex = GetSlotIndex(Slot);
	if (EquipmentSlots.IsValidIndex(SlotIndex))
	{
		return EquipmentSlots[SlotIndex];
	}
	return FInventoryItem();
}

FInventoryItem UMistLandInventoryComponent::GetEquippedWeapon() const
{
	return GetEquippedItem(EEquipSlot::Weapon);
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

TArray<FInventoryItem> UMistLandInventoryComponent::GetItemsByColor(EItemColor Color) const
{
	TArray<FInventoryItem> Result;
	for (const FInventoryItem& Item : BagSlots)
	{
		if (Item.IsEmpty()) continue;
		if (Color == EItemColor::None || Item.Color == Color)
		{
			Result.Add(Item);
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

int32 UMistLandInventoryComponent::FindStackableSlot(int32 ItemId, bool bBind, int32 Amount) const
{
	for (int32 i = 0; i < BagSlots.Num(); ++i)
	{
		if (BagSlots[i].ItemId == ItemId && BagSlots[i].bBind == bBind && BagSlots[i].Count > 0)
		{
			if (BagSlots[i].GetStackSpace() >= Amount || BagSlots[i].GetStackSpace() > 0)
			{
				return i;
			}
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

bool UMistLandInventoryComponent::AddToRecycle(int32 SlotIndex)
{
	if (!BagSlots.IsValidIndex(SlotIndex)) return false;
	if (BagSlots[SlotIndex].IsEmpty()) return false;
	if (!BagSlots[SlotIndex].CanRecycle()) return false;
	if (RecycleSlotIndices.Contains(SlotIndex)) return false;

	RecycleSlotIndices.Add(SlotIndex);
	UE_LOG(LogTemp, Log, TEXT("Added to recycle: %s"), *BagSlots[SlotIndex].ItemName);
	return true;
}

bool UMistLandInventoryComponent::RemoveFromRecycle(int32 SlotIndex)
{
	int32 Index = RecycleSlotIndices.Find(SlotIndex);
	if (Index == INDEX_NONE) return false;

	RecycleSlotIndices.RemoveAt(Index);
	return true;
}

void UMistLandInventoryComponent::ClearRecycleList()
{
	RecycleSlotIndices.Empty();
}

TArray<FRecycleReward> UMistLandInventoryComponent::GetRecyclePreview() const
{
	TArray<FRecycleReward> Rewards;
	TMap<int32, int32> RewardMap;

	for (int32 SlotIndex : RecycleSlotIndices)
	{
		if (!BagSlots.IsValidIndex(SlotIndex)) continue;
		const FInventoryItem& Item = BagSlots[SlotIndex];
		if (!Item.CanRecycle()) continue;

		int32 RewardItemId = Item.RecyclType == 6 ? 9001 : (1000 + Item.RecyclType);
		int32 RewardCount = Item.RecyclGet * Item.Count;

		if (RewardMap.Contains(RewardItemId))
		{
			RewardMap[RewardItemId] += RewardCount;
		}
		else
		{
			RewardMap.Add(RewardItemId, RewardCount);
		}
	}

	for (const auto& Pair : RewardMap)
	{
		FRecycleReward Reward;
		Reward.ItemId = Pair.Key;
		Reward.Count = Pair.Value;
		Reward.ItemName = Pair.Key == 9001 ? TEXT("Renown") : FString::Printf(TEXT("Material %d"), Pair.Key);
		Rewards.Add(Reward);
	}

	return Rewards;
}

bool UMistLandInventoryComponent::ExecuteRecycle()
{
	if (RecycleSlotIndices.Num() == 0) return false;

	TArray<FRecycleReward> Rewards = GetRecyclePreview();

	RecycleSlotIndices.Sort([](int32 A, int32 B) { return A > B; });
	for (int32 SlotIndex : RecycleSlotIndices)
	{
		if (BagSlots.IsValidIndex(SlotIndex))
		{
			UE_LOG(LogTemp, Log, TEXT("Recycled: %s"), *BagSlots[SlotIndex].ItemName);
			BagSlots[SlotIndex] = FInventoryItem();
		}
	}

	for (const FRecycleReward& Reward : Rewards)
	{
		if (Reward.ItemId == 9001)
		{
			Coin += Reward.Count;
			UE_LOG(LogTemp, Log, TEXT("Received %d Renown"), Reward.Count);
		}
		else
		{
			AddToBag(Reward.ItemId, Reward.Count, true, EItemType::Material, EEquipSlot::None, EItemColor::Green, 99, Reward.ItemName);
			UE_LOG(LogTemp, Log, TEXT("Received %s x%d"), *Reward.ItemName, Reward.Count);
		}
	}

	ClearRecycleList();
	OnInventoryChanged.Broadcast();
	return true;
}
