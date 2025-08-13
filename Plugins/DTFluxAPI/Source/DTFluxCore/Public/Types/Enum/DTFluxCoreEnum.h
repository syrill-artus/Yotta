// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DTFluxCoreEnum.generated.h"


UENUM(BlueprintType)
enum class EDTFluxApiDataType : uint8
{
	None = 0 UMETA(DisplayName="None"),

	// Types bidirectionnels (requête/réponse)
	ContestRanking = 1 UMETA(DisplayName="contest-ranking"),
	StageRanking = 2 UMETA(DisplayName="stage-ranking"),
	SplitRanking = 3 UMETA(DisplayName="split-ranking"),
	TeamList = 4 UMETA(DisplayName="team-list"),
	RaceData = 5 UMETA(DisplayName="race-data"),

	// Types uniquement réponse (push du serveur)
	TeamUpdate = 10 UMETA(DisplayName="team-update"),
	StatusUpdate = 11 UMETA(DisplayName="status-update"),
	SplitSensor = 12 UMETA(DisplayName="split-sensor"),

	// Types système
	Error = 99 UMETA(DisplayName="error"),
};

// Alias pour clarifier l'usage
using EDTFluxRequestType = EDTFluxApiDataType;
using EDTFluxResponseType = EDTFluxApiDataType;

// Utilitaires pour valider les usages
namespace DTFluxDataTypeUtils
{
	inline bool CanBeRequested(EDTFluxApiDataType Type)
	{
		return static_cast<uint8>(Type) >= 1 && static_cast<uint8>(Type) <= 5;
	}

	inline bool IsPushOnly(EDTFluxApiDataType Type)
	{
		return static_cast<uint8>(Type) >= 10 && static_cast<uint8>(Type) <= 12;
	}

	inline bool IsValidResponseType(EDTFluxApiDataType Type)
	{
		return Type != EDTFluxApiDataType::None;
	}
}

//
// UENUM(BlueprintType)
// enum class EDTFluxRequestType : uint8
// {
// 	None				= 0 UMETA(DisplayName="None"),
// 	ContestRanking		= 1 UMETA(DisplayName="contest-ranking"),
// 	StageRanking		= 2 UMETA(DisplayName="stage-ranking"),
// 	SplitRanking		= 3 UMETA(DisplayName="split-ranking"),
// 	TeamList			= 4 UMETA(DisplayName="team-list"),
// 	RaceData			= 5 UMETA(DisplayName="race-data"),
// };


UENUM(BlueprintType)
enum class EDTFluxConnectionStatus : uint8
{
	Unset = 0 UMETA(DisplayName="Unset"),
	Connected = 1 << 0 UMETA(DisplayName="Connected"),
	Error = 1 << 1 UMETA(DisplayName="Error"),
	Closed = 1 << 2 UMETA(DisplayName="Closed"),
	NotConnected = 1 << 3 UMETA(DisplayName="NotConnected")
};
