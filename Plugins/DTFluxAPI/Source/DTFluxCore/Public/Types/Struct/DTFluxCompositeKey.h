// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "DTFluxCompositeKey.generated.h"

USTRUCT()
struct FDTFluxCompositeKey
{
	GENERATED_BODY()
};

/**
 * 
 */
USTRUCT(BlueprintType)
struct DTFLUXCORE_API FDTFluxStageKey : public FDTFluxCompositeKey
{
	GENERATED_BODY()
	FDTFluxStageKey() = default;

	FDTFluxStageKey(const int InContestId, const int InStageId)
		: ContestId(InContestId)
		  , StageId(InStageId)
	{
	};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DTFlux|Model")
	int ContestId = -1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DTFlux|Model")
	int StageId = -1;

	friend uint32 GetTypeHash(const FDTFluxStageKey& Key)
	{
		return HashCombine(
			GetTypeHash(Key.ContestId),
			GetTypeHash(Key.StageId)
		);
	}

	bool operator==(const FDTFluxStageKey& Other) const
	{
		return ContestId == Other.ContestId && StageId == Other.StageId;
	}

	FString GetDisplayName() const
	{
		return FString::Printf(TEXT("Contest%i -| Stage%i"), ContestId, StageId);
	}

	FText GetTooltipText() const
	{
		return FText::Format(INVTEXT("Contest{0}|Stage{1}"),
		                     FText::AsNumber(ContestId),
		                     FText::AsNumber(StageId));
	}
};

/**
 * 
 */
USTRUCT(BlueprintType)
struct DTFLUXCORE_API FDTFluxSplitKey : public FDTFluxCompositeKey
{
	GENERATED_BODY()
	FDTFluxSplitKey() = default;

	FDTFluxSplitKey(const int InContestId, const int InStageId, const int InSplitId)
		: ContestId(InContestId)
		  , StageId(InStageId)
		  , SplitId(InSplitId)
	{
	};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DTFlux|Model")
	int ContestId = -1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DTFlux|Model")
	int StageId = -1;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DTFlux|Model")
	int SplitId = -1;

	friend uint32 GetTypeHash(const FDTFluxSplitKey& Key)
	{
		return HashCombine(
			GetTypeHash(Key.ContestId),
			GetTypeHash(Key.StageId),
			GetTypeHash(Key.SplitId)
		);
	}

	bool operator==(const FDTFluxSplitKey& Other) const
	{
		return ContestId == Other.ContestId && StageId == Other.StageId && SplitId == Other.SplitId;
	}

	FString GetDisplayName() const
	{
		return FString::Printf(TEXT("Contest%i | Stage%i | Split%i"), ContestId, StageId, SplitId);
	}

	FText GetTooltipText() const
	{
		return FText::Format(INVTEXT("Contest{0}|Stage{1}|Split{2}"),
		                     FText::AsNumber(ContestId),
		                     FText::AsNumber(StageId),
		                     FText::AsNumber(SplitId)
		);
	}
};


USTRUCT(BlueprintType)
struct DTFLUXCORE_API FDTFluxSplitSensorKey : public FDTFluxCompositeKey
{
	GENERATED_BODY()
public:
	FDTFluxSplitSensorKey() = default;

	FDTFluxSplitSensorKey(const int InContestId, const int InStageId, const int InSplitId, const int InBib) :
		ContestId(InContestId),
		StageId(InStageId),
		SplitId(InSplitId),
		Bib(InBib){};


	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DTFlux|Model")
	int ContestId = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DTFlux|Model")
	int StageId = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DTFlux|Model")
	int SplitId = 0;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="DTFlux|Model")
	int Bib = 0;


	friend uint32 GetTypeHash(const FDTFluxSplitSensorKey& Key)
	{
		return HashCombine(
			GetTypeHash(Key.ContestId),
			GetTypeHash(Key.StageId),
			GetTypeHash(Key.SplitId),
			GetTypeHash(Key.Bib)
		);
	}

	bool operator==(const FDTFluxSplitSensorKey& Other) const
	{
		return ContestId == Other.ContestId && StageId == Other.StageId
			&& SplitId == Other.SplitId && Bib == Other.Bib;
	}

	FString GetDisplayName() const
	{
		return FString::Printf(TEXT("Contest%i | Stage%i | Split%i | Bib%i"), ContestId, StageId, SplitId, Bib);
	}

	FText GetTooltipText() const
	{
		return FText::Format(INVTEXT("Contest{0}|Stage{1}|Split{2}"),
							 FText::AsNumber(ContestId),
							 FText::AsNumber(StageId),
							 FText::AsNumber(SplitId),
							 FText::AsNumber(Bib)
		);
	}
};
