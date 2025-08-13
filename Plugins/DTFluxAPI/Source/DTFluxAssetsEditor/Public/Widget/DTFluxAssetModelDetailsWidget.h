// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Types/Struct/DTFluxRaceDataStructs.h"
#include "Widgets/Views/STreeView.h"
#include "Widgets/Views/SHeaderRow.h"
#include "Assets/DTFluxModelAsset.h"


struct FHierarchicalTreeItem;
class SDTFluxAssetModelDetailsWidget;

// ✅ SOUS-CLASSE DE SMultiColumnTableRow
class SHierarchicalTreeItemRow : public SMultiColumnTableRow<TSharedPtr<FHierarchicalTreeItem>>
{
public:
	SLATE_BEGIN_ARGS(SHierarchicalTreeItemRow)
		{
		}

		SLATE_ARGUMENT(TSharedPtr<FHierarchicalTreeItem>, Item)
		SLATE_ARGUMENT(SDTFluxAssetModelDetailsWidget*, ParentWidget)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs, const TSharedRef<STableViewBase>& InOwnerTableView);

protected:
	virtual TSharedRef<SWidget> GenerateWidgetForColumn(const FName& ColumnName) override;

private:
	TSharedPtr<FHierarchicalTreeItem> Item;
	SDTFluxAssetModelDetailsWidget* ParentWidget;
};

// ✅ STRUCTURE SIMPLE POUR TREEVIEW
struct FHierarchicalTreeItem
{
	enum class EItemType
	{
		Contest,
		Stage,
		Split,
		Participant
	};

	EItemType Type;
	FString Name;
	FString ID;
	FString Details;
	FString Status;
	FString Extra;

	// Données pour retrouver l'élément original
	int32 ContestId = -1;
	int32 StageId = -1;
	int32 SplitId = -1;
	int32 Bib = -1;

	// Enfants pour la hiérarchie
	TArray<TSharedPtr<FHierarchicalTreeItem>> Children;

	FHierarchicalTreeItem(EItemType InType, const FString& InName)
		: Type(InType), Name(InName)
	{
	}

	void AddChild(TSharedPtr<FHierarchicalTreeItem> Child)
	{
		if (Child.IsValid())
		{
			Children.Add(Child);
		}
	}

	// Factory methods pour créer les éléments
	static TSharedPtr<FHierarchicalTreeItem> CreateContest(const FString& ContestName, const FDTFluxContest& Contest)
	{
		TSharedPtr<FHierarchicalTreeItem> Item = MakeShareable(
			new FHierarchicalTreeItem(EItemType::Contest, ContestName));
		Item->ContestId = Contest.ContestId;
		Item->ID = FString::Printf(TEXT("%d"), Contest.ContestId);
		Item->Details = FString::Printf(
			TEXT("%d stages, %d participants"), Contest.Stages.Num(), Contest.ParticipantsBib.Num());
		Item->Status = Contest.Date.ToString(TEXT("%Y-%m-%d"));
		Item->Extra = Contest.IsFinished() ? TEXT("Finished") : TEXT("Active");
		return Item;
	}

	static TSharedPtr<FHierarchicalTreeItem> CreateStage(const FDTFluxStage& Stage, int32 InContestId)
	{
		FString StageName = Stage.Name.IsEmpty() ? FString::Printf(TEXT("Stage %d"), Stage.StageId) : Stage.Name;
		TSharedPtr<FHierarchicalTreeItem> Item = MakeShareable(new FHierarchicalTreeItem(EItemType::Stage, StageName));
		Item->ContestId = InContestId;
		Item->StageId = Stage.StageId;
		Item->ID = FString::Printf(TEXT("%d"), Stage.StageId);
		Item->Details = FString::Printf(TEXT("Start: %s"), *Stage.StartTime.ToString(TEXT("%H:%M")));
		Item->Status = FString::Printf(TEXT("End: %s"), *Stage.EndTime.ToString(TEXT("%H:%M")));
		Item->Extra = FString::Printf(TEXT("Cutoff: %s"), *Stage.CutOff.ToString(TEXT("%H:%M")));
		return Item;
	}

	static TSharedPtr<FHierarchicalTreeItem> CreateSplit(const FDTFluxSplit& Split, int32 InContestId)
	{
		FString SplitName = Split.Name.IsEmpty() ? FString::Printf(TEXT("Split %d"), Split.SplitId) : Split.Name;
		TSharedPtr<FHierarchicalTreeItem> Item = MakeShareable(new FHierarchicalTreeItem(EItemType::Split, SplitName));
		Item->ContestId = InContestId;
		Item->SplitId = Split.SplitId;
		Item->ID = FString::Printf(TEXT("%d"), Split.SplitId);
		Item->Details = FString::Printf(TEXT("rankings"));
		Item->Status = TEXT("-");
		Item->Extra = TEXT("-");
		return Item;
	}

	static TSharedPtr<FHierarchicalTreeItem> CreateParticipant(const FDTFluxParticipant& Participant,
	                                                           UDTFluxModelAsset* InModelAsset = nullptr)
	{
		FString ParticipantName = Participant.GetConcatFormattedName();
		TSharedPtr<FHierarchicalTreeItem> Item = MakeShareable(
			new FHierarchicalTreeItem(EItemType::Participant, ParticipantName));
		Item->Bib = Participant.Bib;
		Item->ContestId = Participant.ContestId;
		Item->ID = FString::Printf(TEXT("%d"), Participant.Bib);
		Item->Details = FString::Printf(TEXT("%s - %d teammates"), *Participant.Category,
		                                Participant.GetTeammate().Num());
		FString Status = UEnum::GetValueAsString(Participant.Status);
		TArray<FString> StatusArray;
		Status.ParseIntoArray(StatusArray, TEXT("::"));
		Item->Status = StatusArray.Last();
		Item->Extra = Participant.Club;
		return Item;
	}
};

typedef TSharedPtr<FHierarchicalTreeItem> FHierarchicalTreeItemPtr;

/**
 * ModelAsset TreeviewWidget
 */
class DTFLUXASSETSEDITOR_API SDTFluxAssetModelDetailsWidget : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SDTFluxAssetModelDetailsWidget)
		{
		}

		SLATE_ARGUMENT(UDTFluxModelAsset*, ModelAsset)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
	void RefreshData();

	FSlateColor GetItemTypeColor(FHierarchicalTreeItem::EItemType Type) const;
	const FSlateBrush* GetItemIcon(FHierarchicalTreeItem::EItemType Type) const;

private:
	UDTFluxModelAsset* ModelAsset = nullptr;
	TArray<FHierarchicalTreeItemPtr> RootItems;
	TArray<FHierarchicalTreeItemPtr> ParticipantItems;

	TSharedPtr<STreeView<FHierarchicalTreeItemPtr>> ContestTreeView;
	TSharedPtr<STreeView<FHierarchicalTreeItemPtr>> ParticipantTreeView;
	TSharedPtr<STextBlock> StatsText;
	TSharedPtr<STextBlock> SelectionText;

	void BuildContestHierarchy();
	void BuildParticipantList();

	TSharedRef<ITableRow> OnGenerateRowForTree(FHierarchicalTreeItemPtr Item,
	                                           const TSharedRef<STableViewBase>& OwnerTable);
	void OnGetChildrenForTree(FHierarchicalTreeItemPtr Item, TArray<FHierarchicalTreeItemPtr>& OutChildren);
	void OnTreeSelectionChanged(FHierarchicalTreeItemPtr SelectedItem, ESelectInfo::Type SelectInfo);
	void OnSetExpansionRecursive(FHierarchicalTreeItemPtr Item, bool bIsExpanded);

	FReply OnRefreshClicked();
	FReply OnExpandAllClicked();
	FReply OnCollapseAllClicked();

	EActiveTimerReturnType ForceInitialLayout(double InCurrentTime, float InDeltaTime);

	FText GetStatsText() const;
};
