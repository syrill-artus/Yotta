// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DTFluxTeamListStruct.h"
#include "UObject/Object.h"
#include "DTFluxSplitSensor.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FDTFluxSplitSensorInfo
{
	GENERATED_BODY()

public:
	FDTFluxSplitSensorInfo() = default;
	FDTFluxSplitSensorInfo(const FString InSplitName):
	Bib(-1),
	ContestId(-1),
	StageId(-1),
	SplitId(-1),
	Time(""),
	Gap("-"),
	Rank(-1),
	SplitName(InSplitName)
	{
	};
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	int Bib = -1;
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	int ContestId = -1;
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	int StageId = -1;
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	int SplitId = -1;
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	FString Time = "";
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	FString Gap = "-";
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	int Rank = -1;
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	FString SplitName = "";
};


USTRUCT(BlueprintType)
struct FDTFluxSplitHistory
{
	GENERATED_BODY()
	
public:
	FDTFluxSplitHistory() = default;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	FDTFluxParticipant Participant = FDTFluxParticipant();
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	TArray<FDTFluxSplitSensorInfo> SplitSensors = TArray<FDTFluxSplitSensorInfo>();
};
