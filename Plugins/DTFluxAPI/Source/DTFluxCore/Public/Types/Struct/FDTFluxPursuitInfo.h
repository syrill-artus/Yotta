// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DTFluxTeamListStruct.h"
#include "UObject/Object.h"
#include "FDTFluxPursuitInfo.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct FDTFluxPursuitInfo
{
	GENERATED_BODY()

	FDTFluxPursuitInfo() = default;

	FDTFluxPursuitInfo(int InBib, FDateTime InStartTime, bool InbIsMassStart = false) :
		bIsMassStart(InbIsMassStart),
		Bib(InBib),
		StartTime(InStartTime)
	{
	};

	//TODO : Set this property to BlueprintReadOnly
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool bIsMassStart = false;

	//TODO : Set this property to BlueprintReadOnly
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int Bib = -1;

	//TODO : Set this property to BlueprintReadOnly
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FDateTime StartTime;

	UPROPERTY()
	int ContestId = -1;
};
