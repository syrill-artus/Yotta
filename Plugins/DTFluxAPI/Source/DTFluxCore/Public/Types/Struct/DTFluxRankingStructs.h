// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DTFluxCompositeKey.h"
#include "UObject/Object.h"
#include "DTFluxRankingStructs.generated.h"


USTRUCT(BlueprintType)
struct DTFLUXCORE_API FDTFluxBaseRankings
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FDateTime ReceivedAt = FDateTime::Now();

	bool IsSealed(const FDateTime EndTime) const;
};

/**
 * @struct FDTFluxContestRanking
 * Representing a contest ranking for a participant 
 */
USTRUCT(BlueprintType, Category="DTFlux|Model")
struct DTFLUXCORE_API FDTFluxContestRanking
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	int Bib;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	int Rank;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString Gap;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString Time;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere);
	FString SpeedSwimAverage;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere);
	FString SpeedRunningAverage;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere);
	FString SpeedTotalAverage;
	void Dump() const;
};


USTRUCT(BlueprintType)
struct FDTFluxContestRankings : public FDTFluxBaseRankings
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model|Ranking", VisibleAnywhere)
	TArray<FDTFluxContestRanking> Rankings;
	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model|Ranking", VisibleAnywhere)
	int ContestId;
	//TODO check if necessary ???
	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model|Ranking", VisibleAnywhere)
	FString ContestName;

	void SetName(const FString Name)
	{
		ContestName = Name;
	}
};

/**
 * @struct FDTFluxDetailedRankingItem
 * Representing a stage ranking for a participant
 */
USTRUCT(BlueprintType, Category="DTFlux|Model")
struct DTFLUXCORE_API FDTFluxDetailedRankingItem
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	int Bib;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	int Rank;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString Gap;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString Time;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString TimeSwim;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString TimeTransition;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString TimeRun;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString TimeStart;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FDateTime StartTime;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString SpeedRunning;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString SpeedTotal;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", VisibleAnywhere)
	FString SpeedSwim;
	void Dump() const;
};

USTRUCT(BlueprintType)
struct FDTFluxDetailedRankings : public FDTFluxBaseRankings
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model|Ranking", VisibleAnywhere)
	int ContestId = -1;
	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model|Ranking", VisibleAnywhere)
	int StageId = -1;
	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model|Ranking", VisibleAnywhere)
	TArray<FDTFluxDetailedRankingItem> Rankings;
};

/**
 * @struct FDTFluxStageRanking
 * Representing a stage ranking for a participant
 * This struct is only a cosmetic Struct
 */
USTRUCT(BlueprintType)
struct FDTFluxStageRanking : public FDTFluxDetailedRankingItem
{
	GENERATED_BODY()
};


/**
 * @struct FDTFluxSplitRanking
 * Representing a split ranking for a participant
 * This struct is only a cosmetic Struct
 */
USTRUCT(BlueprintType, Category="DTFlux|Model")
struct DTFLUXCORE_API FDTFluxSplitRanking : public FDTFluxDetailedRankingItem
{
	GENERATED_BODY()
};


/**
 * @struct FDTFluxStageRankings
 * StageRanking Container Struct
 */
USTRUCT(BlueprintType)
struct FDTFluxStageRankings : public FDTFluxDetailedRankings
{
	GENERATED_BODY()
	inline FDTFluxStageKey GetKeyFrom(const FDTFluxStageRankings& InRankings)
	{
		return FDTFluxStageKey(InRankings.ContestId, InRankings.StageId);
	}

	inline FDTFluxStageKey GetCompositeKey() const
	{
		return FDTFluxStageKey(ContestId, StageId);
	}

	inline bool IsInitialized() const
	{
		return ContestId > 0 && StageId > 0;
	}

	void Initialize()
	{
		for (auto& Ranking : Rankings)
		{
			FDateTime RankingStartTime;
			if (Ranking.TimeStart != "")
			{
				TArray<FString> Exploded;
				Ranking.TimeStart.ParseIntoArray(Exploded, TEXT(":"), true);
				if (Exploded.Num() == 3)
				{
					//TODO: Pas sur que ce soit super de le mettre à ce jour ???
					FDateTime Now = FDateTime::Now();
					RankingStartTime = FDateTime(Now.GetYear(), Now.GetMonth(), Now.GetDay(),
					                             FCString::Atoi(*Exploded[0]), FCString::Atoi(*Exploded[1]),
					                             FCString::Atoi(*Exploded[2]));
				}
			}
			Ranking.StartTime = RankingStartTime;
		}
	}
};


USTRUCT(BlueprintType)
struct FDTFluxSplitRankings : public FDTFluxDetailedRankings
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model|Ranking", VisibleAnywhere)
	int SplitId;

	inline static FDTFluxSplitKey GetKeyFrom(const FDTFluxSplitRankings& InRankings)
	{
		return FDTFluxSplitKey(InRankings.ContestId, InRankings.StageId, InRankings.SplitId);
	}

	inline FDTFluxSplitKey GetCompositeKey() const
	{
		return FDTFluxSplitKey(ContestId, StageId, SplitId);
	}

	inline bool IsInitialized() const
	{
		return ContestId > 0 && StageId > 0 && SplitId > 0;
	}
};
