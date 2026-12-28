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

USTRUCT(BlueprintType)
struct FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ItemId = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Count = 0;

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
	FString ItemName;

	// Recycle
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RecyclType = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 RecyclGet = 0;

	bool IsValid() const { return ItemId > 0 && Count > 0; }
	bool IsEmpty() const { return !IsValid(); }
	bool CanRecycle() const { return RecyclType > 0 && RecyclGet > 0; }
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

UCLASS(ClassGroup=(MistLand), meta=(BlueprintSpawnableComponent))
class MISTLAND_CLIENT_API UMistLandInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMistLandInventoryComponent();

	UPROPERTY(BlueprintAssignable, Category="Inventory")
	FOnInventoryChanged OnInventoryChanged;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	TArray<FInventoryItem> BagSlots;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	TArray<FInventoryItem> StorageSlots;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	TArray<FInventoryItem> EquipmentSlots;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	int64 Gold = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	int64 GoldBind = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	int64 Coin = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Inventory")
	int64 CoinBind = 0;

	// Recycle list
	UPROPERTY(BlueprintReadOnly, Category="Inventory")
	TArray<int32> RecycleSlotIndices;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool AddToBag(int32 ItemId, int32 Count, bool bBind = false, EItemType Type = EItemType::None, const FString& Name = TEXT(""), int32 RecyclType = 0, int32 RecyclGet = 0);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool RemoveFromBag(int32 SlotIndex, int32 Count);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool UseItem(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool MoveBagToStorage(int32 BagIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool MoveStorageToBag(int32 StorageIndex);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool EquipItem(int32 BagIndex, int32 EquipSlot);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool UnequipItem(int32 EquipSlot);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	TArray<FInventoryItem> GetItemsByTab(EItemTab Tab) const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 FindEmptyBagSlot() const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	int32 FindStackableSlot(int32 ItemId, bool bBind) const;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	FInventoryItem GetItem(int32 SlotIndex) const;

	// Recycle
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

protected:
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;

private:
	static constexpr int32 DefaultBagSlots = 100;
	static constexpr int32 DefaultStorageSlots = 20;
	static constexpr int32 EquipmentSlotCount = 11;
};
