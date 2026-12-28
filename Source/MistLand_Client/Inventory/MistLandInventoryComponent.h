#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MistLandInventoryComponent.generated.h"

UENUM(BlueprintType)
enum class EItemTab : uint8
{
	All,
	Equipment,
	Consumable,
	Material
};

UENUM(BlueprintType)
enum class EItemType : uint8
{
	None,
	Equipment,
	Consumable,
	Material
};

UENUM(BlueprintType)
enum class EItemColor : uint8
{
	None = 0,
	Green = 1,
	Blue = 2,
	Purple = 3,
	Orange = 4,
	Red = 5,
	Pink = 6
};

UENUM(BlueprintType)
enum class EEquipSlot : uint8
{
	None = 0,
	Weapon,
	OffHand,
	Helmet,
	Chest,
	Gloves,
	Legs,
	Boots,
	Ring1,
	Ring2,
	Necklace,
	Cape
};

USTRUCT(BlueprintType)
struct FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ItemId = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Count = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 StackLimit = 99;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bBind = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bHasParam = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int64 InvalidTime = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 GoldPrice = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EItemType ItemType = EItemType::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EEquipSlot EquipSlot = EEquipSlot::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EItemColor Color = EItemColor::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Attack = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Defense = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RecyclType = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RecyclGet = 0;

	bool IsValid() const { return ItemId > 0 && Count > 0; }
	bool IsEmpty() const { return !IsValid(); }
	bool CanRecycle() const { return RecyclType > 0 && RecyclGet > 0; }
	bool IsWeapon() const { return EquipSlot == EEquipSlot::Weapon; }
	bool CanStack(int32 Amount) const { return Count + Amount <= StackLimit; }
	int32 GetStackSpace() const { return StackLimit - Count; }
};

USTRUCT(BlueprintType)
struct FRecycleReward
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ItemId = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Count = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString ItemName;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponEquipped, const FInventoryItem&, Weapon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponUnequipped);

UCLASS(ClassGroup=(MistLand), meta=(BlueprintSpawnableComponent))
class MISTLAND_CLIENT_API UMistLandInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMistLandInventoryComponent();

	UPROPERTY(BlueprintAssignable, Category="Inventory")
	FOnInventoryChanged OnInventoryChanged;

	UPROPERTY(BlueprintAssignable, Category="Inventory")
	FOnWeaponEquipped OnWeaponEquipped;

	UPROPERTY(BlueprintAssignable, Category="Inventory")
	FOnWeaponUnequipped OnWeaponUnequipped;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	TArray<FInventoryItem> BagSlots;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	TArray<FInventoryItem> StorageSlots;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	TArray<FInventoryItem> EquipmentSlots;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	TArray<int32> HotbarSlots;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	int64 Gold = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	int64 GoldBind = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	int64 Coin = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	int64 CoinBind = 0;

	UPROPERTY(BlueprintReadOnly, Category="Inventory")
	TArray<int32> RecycleSlotIndices;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool AddToBag(int32 ItemId, int32 Count, bool bBind = false, EItemType Type = EItemType::None, EEquipSlot EquipSlot = EEquipSlot::None, EItemColor Color = EItemColor::None, int32 StackLimit = 99, const FString& Name = TEXT(""), int32 RecyclType = 0, int32 RecyclGet = 0);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool RemoveFromBag(int32 SlotIndex, int32 Count);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool UseItem(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool MoveBagToStorage(int32 BagIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool MoveStorageToBag(int32 StorageIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool SwapBagSlots(int32 SlotA, int32 SlotB);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool SplitStack(int32 SlotIndex, int32 Amount);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool DropItem(int32 SlotIndex, int32 Count);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void SortBag();

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool SetHotbarSlot(int32 HotbarIndex, int32 BagSlotIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool UseHotbarSlot(int32 HotbarIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool EquipItem(int32 BagIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool UnequipItem(EEquipSlot Slot);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	FInventoryItem GetEquippedItem(EEquipSlot Slot) const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	FInventoryItem GetEquippedWeapon() const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	TArray<FInventoryItem> GetItemsByTab(EItemTab Tab) const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	TArray<FInventoryItem> GetItemsByColor(EItemColor Color) const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 FindEmptyBagSlot() const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 FindStackableSlot(int32 ItemId, bool bBind, int32 Amount) const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	FInventoryItem GetItem(int32 SlotIndex) const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool AddToRecycle(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool RemoveFromRecycle(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void ClearRecycleList();

	UFUNCTION(BlueprintCallable, Category="Inventory")
	TArray<FRecycleReward> GetRecyclePreview() const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool ExecuteRecycle();

	UFUNCTION(BlueprintCallable, Category="Inventory")
	static FString GetSlotName(EEquipSlot Slot);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	static FString GetColorName(EItemColor Color);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	static FLinearColor GetColorValue(EItemColor Color);

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;

private:
	static constexpr int32 DefaultBagSlots = 100;
	static constexpr int32 DefaultStorageSlots = 20;
	static constexpr int32 EquipmentSlotCount = 11;
	static constexpr int32 HotbarSlotCount = 10;

	int32 GetSlotIndex(EEquipSlot Slot) const;
};
