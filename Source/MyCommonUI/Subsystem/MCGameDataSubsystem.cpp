#include "Subsystem/MCGameDataSubsystem.h"
#include "AssetRegistry/AssetData.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "MyCommonUI.h"

namespace
{
	const FName DataTableDirectory(TEXT("/Game/MyCommonUI/Data/DataTable/Registered"));
	const FName DataAssetDirectory(TEXT("/Game/MyCommonUI/Data/DataAsset"));

	void FindAssetsInDirectory(IAssetRegistry& InAssetRegistry, FName InDirectory, const UClass& InAssetClass, TArray<FAssetData>& OutAssetDataArray)
	{
#if WITH_EDITOR
		InAssetRegistry.ScanPathsSynchronous({ InDirectory.ToString() });
#endif

		FARFilter Filter;
		Filter.PackagePaths.Add(InDirectory);
		Filter.ClassPaths.Add(InAssetClass.GetClassPathName());
		Filter.bRecursivePaths = true;
		Filter.bRecursiveClasses = true;

		InAssetRegistry.GetAssets(Filter, OutAssetDataArray);
	}
}

void UMCGameDataSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	IAssetRegistry& AssetRegistry = FAssetRegistryModule::GetRegistry();
	RegisterDataTables(AssetRegistry);
	RegisterDataAssets(AssetRegistry);
}

void UMCGameDataSubsystem::Deinitialize()
{
	DataTableMap.Reset();
	AssetMap.Reset();
	Super::Deinitialize();
}

void UMCGameDataSubsystem::RegisterDataTables(IAssetRegistry& InAssetRegistry)
{
	TArray<FAssetData> AssetDataArray;
	FindAssetsInDirectory(InAssetRegistry, DataTableDirectory, *UDataTable::StaticClass(), AssetDataArray);

	for (const FAssetData& AssetData : AssetDataArray)
	{
		UDataTable* DataTable = Cast<UDataTable>(AssetData.GetAsset());
		if (DataTable == nullptr)
		{
			UE_LOG(LogMyCommonUI, Warning, TEXT("Failed to load DataTable: %s"), *AssetData.GetObjectPathString());
			continue;
		}

		const UScriptStruct* RowStruct = DataTable->GetRowStruct();
		if (RowStruct == nullptr)
		{
			UE_LOG(LogMyCommonUI, Warning, TEXT("DataTable has no Row Structure: %s"), *DataTable->GetPathName());
			continue;
		}

		if (TObjectPtr<UDataTable>* RegisteredDataTable = DataTableMap.Find(RowStruct))
		{
			UE_LOG(LogMyCommonUI, Error, TEXT("Duplicate DataTable Row Structure %s in %s. Lookup for this Row Structure is disabled."),
				*RowStruct->GetPathName(), *DataTable->GetPathName());
			
			*RegisteredDataTable = nullptr;			
			continue;
		}

		DataTableMap.Add(RowStruct, DataTable);
	}
}

void UMCGameDataSubsystem::RegisterDataAssets(IAssetRegistry& InAssetRegistry)
{
	TArray<FAssetData> AssetDataArray;
	FindAssetsInDirectory(InAssetRegistry, DataAssetDirectory, *UDataAsset::StaticClass(), AssetDataArray);

	for (const FAssetData& AssetData : AssetDataArray)
	{
		UDataAsset* DataAsset = Cast<UDataAsset>(AssetData.GetAsset());
		if (DataAsset == nullptr)
		{
			UE_LOG(LogMyCommonUI, Warning, TEXT("Failed to load Data Asset: %s"), *AssetData.GetObjectPathString());
			continue;
		}

		const UClass* AssetClass = DataAsset->GetClass();
		if (TObjectPtr<UDataAsset>* RegisteredAsset = AssetMap.Find(AssetClass))
		{
			if (const UDataAsset* ExistingAsset = RegisteredAsset->Get())
			{
				UE_LOG(LogMyCommonUI, Error, TEXT("Duplicate Data Asset class %s in %s and %s. Lookup for this class is disabled."),
					*AssetClass->GetPathName(), *ExistingAsset->GetPathName(), *DataAsset->GetPathName());
				*RegisteredAsset = nullptr;
			}
			continue;
		}

		AssetMap.Add(AssetClass, DataAsset);
	}
}
