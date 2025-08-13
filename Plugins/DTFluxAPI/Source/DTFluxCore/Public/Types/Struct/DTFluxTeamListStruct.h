// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Types/Enum/DTFluxModelEnums.h"
#include "DTFluxTeamListStruct.generated.h"

// Forward declarations
class UDTFluxModelAsset;
class UDTFluxParticipantFactory;

USTRUCT()
struct DTFLUXCORE_API FDTFluxTeamListItemDefinition
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FString Type = "team-list-item";

	UPROPERTY()
	int ContestId = 0;

	UPROPERTY()
	int Bib = 0;

	UPROPERTY()
	FString FirstName;

	UPROPERTY()
	FString LastName;

	UPROPERTY()
	FString FirstName2 = "";

	UPROPERTY()
	FString LastName2 = "";

	UPROPERTY()
	FString Team = "";

	UPROPERTY()
	FString Gender;

	UPROPERTY()
	FString Gender2;

	UPROPERTY()
	bool Elite = false;

	UPROPERTY()
	FString Category;

	UPROPERTY()
	int Status = 0;

	UPROPERTY()
	FString Club;
};

USTRUCT(BlueprintType, Category="DTFlux|Model")
struct DTFLUXCORE_API FDTFluxPerson
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	FString FirstName;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	FString LastName;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	FString Gender;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	FString FunctionLine1 = TEXT("");

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	FString FunctionLine2 = TEXT("");

	bool operator==(const FDTFluxPerson& Right) const;
	bool operator!=(const FDTFluxPerson& Right) const;
	bool operator==(const int Length) const;
	bool operator!=(const int Length) const;

	FString GetNormalizedString() const;

	bool IsValid() const;
};

USTRUCT(BlueprintType, Category="DTFlux|Model")
struct DTFLUXCORE_API FDTFluxParticipant
{
	GENERATED_BODY()

	friend class UDTFluxModelAsset;
	friend class UDTFluxParticipantFactory;

public:
	FDTFluxParticipant();

	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", EditAnywhere)
	int Bib = -1;

	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", EditAnywhere)
	int ContestId = -1;

	UPROPERTY(BlueprintReadOnly, Category="DTFlux|Model", EditAnywhere)
	FString Category;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	FString Club;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	bool Elite = false;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	EDTFluxParticipantStatusType Status;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	FString Team;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model", EditAnywhere)
	bool bIsMassStartParticipant = false;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Model")
	int CurrentSplit = -1;

	bool IsDefault() const;

	void AddTeammate(const FDTFluxPerson& Person);
	void AddTeammate(const FString& LastName, const FString& FirstName, const FString& Gender);

	int GetTeammateNum() const;

	bool IsTeam() const;


	const TArray<FDTFluxPerson>& GetTeammate() const;

	FString GetFormattedName(const int MaxChar = 15, 
	                        const FString& Separator = FString(". "),
	                        const FString& OverflowChar = FString("...")) const;

	FString GetConcatFormattedName(const int MaxChar = 20, 
	                              const FString& Separator = FString(". "),
	                              const FString& OverflowChar = FString("..."),
	                              const FString& BibSeparator = FString(". ")) const;

	FText GetFormattedNameText(const int MaxChar = 15, 
	                          const FString& Separator = FString(". "),
	                          const FString& OverflowChar = FString("...")) const;

	FText GetConcatFormattedNameText(const int MaxChar = 20, 
	                                const FString& Separator = FString(". "),
	                                const FString& OverflowChar = FString("..."),
	                                const FString& BibSeparator = FString(". ")) const;

	static FString GetFormattedName(const FDTFluxParticipant& Participant, 
	                               const int MaxChar = 15,
	                               const FString& Separator = FString(". "),
	                               const FString& OverflowChar = FString("..."));

	static FString GetConcatFormattedName(const FDTFluxParticipant& Participant, 
	                                     const int MaxChar = 15,
	                                     const FString& Separator = FString(". "),
	                                     const FString& OverflowChar = FString("..."),
	                                     const FString& BibSeparator = FString(". "));

	static FText GetFormattedNameText(const FDTFluxParticipant& Participant, 
	                                 const int MaxChar = 15,
	                                 const FString& Separator = FString(". "),
	                                 const FString& OverflowChar = FString("..."));

	static FText GetConcatFormattedNameText(const FDTFluxParticipant& Participant, 
	                                       const int MaxChar = 15,
	                                       const FString& Separator = FString(". "),
	                                       const FString& OverflowChar = FString("..."),
	                                       const FString& BibSeparator = FString(". "));

	static FDTFluxParticipant CreateFromJson(const TSharedPtr<FJsonObject>& JsonObject);

protected:
	UPROPERTY(Category="DTFlux|Model", VisibleAnywhere)
	TArray<FDTFluxPerson> Teammate;

private:
	explicit FDTFluxParticipant(const TSharedPtr<FJsonObject>& JsonObject);
};


USTRUCT(BlueprintType)
struct DTFLUXCORE_API FDTFluxTeamListDefinition
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TArray<FDTFluxParticipant> Participants;
};


USTRUCT(BlueprintType)
struct DTFLUXCORE_API FDTFluxTeamStatusUpdate
{
	GENERATED_BODY()

public:
	FDTFluxTeamStatusUpdate() = default;
	FDTFluxTeamStatusUpdate(const int InBib, const int InStatus);

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Participant")
	int Bib = -1;

	UPROPERTY(BlueprintReadWrite, Category="DTFlux|Participant")
	EDTFluxParticipantStatusType Status = EDTFluxParticipantStatusType::Unknown;
};