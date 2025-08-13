// Fill out your copyright notice in the Description page of Project Settings.

#include "Types/Struct/DTFluxRankingStructs.h"
#include "DTFluxCoreModule.h"

bool FDTFluxBaseRankings::IsSealed(const FDateTime EndTime) const

{
	return ReceivedAt >= EndTime;
}

void FDTFluxContestRanking::Dump() const
{
	UE_LOG(logDTFluxCore, Log,
	       TEXT("FDTFluxContestRanking ->> \n \"rank\" : %d, Participant with Bib %d \"Gap\" : %s, \"Time\" : %s "),
	       Rank, Bib, *Gap, *Time);
};
