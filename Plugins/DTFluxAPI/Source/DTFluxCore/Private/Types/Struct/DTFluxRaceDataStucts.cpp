// Fill out your copyright notice in the Description page of Project Settings.

#include "Types/Struct/DTFluxRaceDataStructs.h"

bool FDTFluxStage::IsFinished() const
{
	return EndTime <= FDateTime::Now();
}

bool FDTFluxContest::IsFinished() const
{
	return EndTime <= FDateTime::Now();
}

void FDTFluxContest::UpdateEndTime()
{
	TArray<FDTFluxStage> TempStages = Stages;
	TempStages.Sort([](const FDTFluxStage& A, const FDTFluxStage& B)
	{
		return A.EndTime < B.EndTime;
	});
	EndTime = TempStages.Last().EndTime;
}

int FDTFluxContest::GetLastStageId()
{
	if (LastStageId <= 0)
	{
		UpdateLastStageId();
	}
	return LastStageId;
}

void FDTFluxContest::UpdateLastStageId()
{
	TArray<FDTFluxStage> TempStages = Stages;
	TempStages.Sort([](const FDTFluxStage& A, const FDTFluxStage& B)
	{
		return A.StageId < B.StageId;
	});
	LastStageId = TempStages.Last().StageId;
}

FDTFluxStage& FDTFluxContest::GetLastStage() const
{
	TArray<FDTFluxStage> TempStages = Stages;
	TempStages.Sort([](const FDTFluxStage& A, const FDTFluxStage& B)
	{
		return A.StageId < B.StageId;
	});
	return TempStages.Last();
}

bool FDTFluxContest::GetStage(const int StageID, FDTFluxStage& OutStage) const
{
	if (Stages.Num() == 0)
	{
		return false;
	}
	for (const FDTFluxStage& Stage : Stages)
	{
		if (Stage.StageId == StageID)
		{
			OutStage = Stage;
			return true;
		}
	}
	return false;
}
