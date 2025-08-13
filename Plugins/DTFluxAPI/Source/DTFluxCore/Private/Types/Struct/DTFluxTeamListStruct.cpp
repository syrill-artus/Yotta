// Fill out your copyright notice in the Description page of Project Settings.

#include "Types/Struct/DTFluxTeamListStruct.h"
#include "DTFluxCoreModule.h"
#include "Dom/JsonObject.h"

// ===================================
// FDTFluxPerson Implementation
// ===================================

bool FDTFluxPerson::operator==(const FDTFluxPerson& Right) const
{
	return GetNormalizedString() == Right.GetNormalizedString();
}

bool FDTFluxPerson::operator!=(const FDTFluxPerson& Right) const
{
	return !(*this == Right);
}

bool FDTFluxPerson::operator==(const int Length) const
{
	return GetNormalizedString().Len() == Length;
}

bool FDTFluxPerson::operator!=(const int Length) const
{
	return !(*this == Length);
}

FString FDTFluxPerson::GetNormalizedString() const
{
	return FirstName.ToLower() + LastName.ToLower() + Gender.ToLower();
}

bool FDTFluxPerson::IsValid() const
{
	return !FirstName.TrimStartAndEnd().IsEmpty() &&
		!LastName.TrimStartAndEnd().IsEmpty() &&
		!Gender.TrimStartAndEnd().IsEmpty();
}

FDTFluxParticipant::FDTFluxParticipant()
	: Bib(-1)
	  , ContestId(-1)
	  , Elite(false)
	  , Status(static_cast<EDTFluxParticipantStatusType>(0))
	  , bIsMassStartParticipant(false)
	  , CurrentSplit(-1)
{
	Teammate.Reset();
}

FDTFluxParticipant::FDTFluxParticipant(const TSharedPtr<FJsonObject>& JsonObject)
	: Bib(JsonObject->GetIntegerField(TEXT("bib")))
	  , ContestId(JsonObject->GetIntegerField(TEXT("contestId")))
	  , Category(JsonObject->GetStringField(TEXT("category")))
	  , Club(JsonObject->GetStringField(TEXT("club")))
	  , Elite(JsonObject->GetBoolField(TEXT("elite")))
	  , Status(static_cast<EDTFluxParticipantStatusType>(JsonObject->GetIntegerField(TEXT("status"))))
	  , Team(JsonObject->GetStringField(TEXT("team")))
	  , CurrentSplit(-1)
{
	UE_LOG(logDTFluxCore, Log, TEXT("Creating participant from JSON - Bib: %d, Contest: %d"), Bib, ContestId);

	for (uint8 Index = 1; Index <= 10; Index++)
	{
		FString FirstNameKey = Index == 1 ? TEXT("firstName") : FString::Printf(TEXT("firstName%d"), Index);
		FString LastNameKey = Index == 1 ? TEXT("lastName") : FString::Printf(TEXT("lastName%d"), Index);
		FString GenderKey = Index == 1 ? TEXT("gender") : FString::Printf(TEXT("gender%d"), Index);

		// Vérifie si au moins un des champs existe
		if (!JsonObject->HasField(FirstNameKey) && !JsonObject->HasField(LastNameKey) && !JsonObject->
			HasField(GenderKey))
		{
			break;
		}

		const FString FirstName = JsonObject->GetStringField(FirstNameKey);
		const FString LastName = JsonObject->GetStringField(LastNameKey);
		const FString Gender = JsonObject->GetStringField(GenderKey);

		if (FirstName.TrimStartAndEnd().IsEmpty() && LastName.TrimStartAndEnd().IsEmpty())
		{
			continue;
		}

		FDTFluxPerson Person;
		Person.FirstName = FirstName.TrimStartAndEnd();
		Person.LastName = LastName.TrimStartAndEnd();
		Person.Gender = Gender.TrimStartAndEnd();

		if (Person.IsValid())
		{
			Teammate.Add(Person);
			UE_LOG(logDTFluxCore, Verbose, TEXT("Added person %d: %s %s (%s)"),
			       Index, *Person.FirstName, *Person.LastName, *Person.Gender);
		}
		else
		{
			UE_LOG(logDTFluxCore, Warning, TEXT("Invalid person data at index %d: '%s' '%s' '%s'"),
			       Index, *FirstName, *LastName, *Gender);
		}
	}

	UE_LOG(logDTFluxCore, Log, TEXT("Participant created with %d teammates"), Teammate.Num());
}

bool FDTFluxParticipant::IsDefault() const
{
	return Bib == -1
		&& ContestId == -1
		&& Category.IsEmpty()
		&& Club.IsEmpty()
		&& !Elite
		&& Status == static_cast<EDTFluxParticipantStatusType>(0)
		&& Team.IsEmpty()
		&& !bIsMassStartParticipant
		&& CurrentSplit == -1
		&& Teammate.IsEmpty();
}

void FDTFluxParticipant::AddTeammate(const FDTFluxPerson& Person)
{
	if (Person.IsValid())
	{
		Teammate.Add(Person);
		UE_LOG(logDTFluxCore, Verbose, TEXT("Added teammate: %s %s"), *Person.FirstName, *Person.LastName);
	}
	else
	{
		UE_LOG(logDTFluxCore, Warning, TEXT("Cannot add invalid teammate: %s %s"), *Person.FirstName, *Person.LastName);
	}
}

void FDTFluxParticipant::AddTeammate(const FString& LastName, const FString& FirstName, const FString& Gender)
{
	FDTFluxPerson Person;
	Person.FirstName = FirstName.TrimStartAndEnd();
	Person.LastName = LastName.TrimStartAndEnd();
	Person.Gender = Gender.TrimStartAndEnd();

	AddTeammate(Person);
}

int FDTFluxParticipant::GetTeammateNum() const
{
	return Teammate.Num();
}

bool FDTFluxParticipant::IsTeam() const
{
	UE_LOG(logDTFluxCore, Verbose, TEXT("IsTeam() -> %s, Teamate Num %i"),
	       Team.IsEmpty() ? TEXT("TRUE") : TEXT("FALSE"), Teammate.Num());
	return !Team.IsEmpty();
}

const TArray<FDTFluxPerson>& FDTFluxParticipant::GetTeammate() const
{
	return Teammate;
}

FString FDTFluxParticipant::GetFormattedName(const int MaxChar, const FString& Separator,
                                             const FString& OverflowChar) const
{
	if (MaxChar <= 0)
	{
		return TEXT("");
	}

	if (Teammate.Num() == 0)
	{
		return "";
	}
	if (IsTeam())
	{
		FString FullName;
		UE_LOG(logDTFluxCore, Verbose, TEXT("Participant is a team"));
		if (!Team.IsEmpty())
		{
			FullName = Team;
		}
		else
		{
			TArray<FString> Names;
			for (const FDTFluxPerson& Person : Teammate)
			{
				Names.Add(Person.LastName);
			}
			FullName = FString::Join(Names, TEXT("/"));
		}
		FullName = FullName.ToUpper();
		if (FullName.Len() <= MaxChar)
		{
			return FullName;
		}
		return FullName.Left(MaxChar) + OverflowChar;
	}
	FString FirstName = Teammate[0].FirstName;
	FString LastName = Teammate[0].LastName;
	FString Initial;
	if (!FirstName.IsEmpty())
	{
		Initial = FirstName.Left(1).ToUpper() + Separator;
	}
	const FString FormattedLastName = LastName.ToUpper();
	FString FullName = Initial + FormattedLastName;
	if (FullName.Len() <= MaxChar)
	{
		return FullName;
	}
	return FullName.Left(MaxChar) + OverflowChar;
}

FString FDTFluxParticipant::GetConcatFormattedName(const int MaxChar, const FString& Separator,
                                                   const FString& OverflowChar, const FString& BibSeparator) const
{
	FString BibText = FString::FromInt(Bib) + BibSeparator;
	int32 RemainingChars = MaxChar - BibText.Len();

	if (RemainingChars <= 0)
	{
		return BibText.Left(MaxChar);
	}

	FString FormattedName = GetFormattedName(RemainingChars, Separator, OverflowChar);
	return BibText + FormattedName;
}

FText FDTFluxParticipant::GetFormattedNameText(const int MaxChar, const FString& Separator,
                                               const FString& OverflowChar) const
{
	return FText::FromString(GetFormattedName(MaxChar, Separator, OverflowChar));
}

FText FDTFluxParticipant::GetConcatFormattedNameText(const int MaxChar, const FString& Separator,
                                                     const FString& OverflowChar, const FString& BibSeparator) const
{
	return FText::FromString(GetConcatFormattedName(MaxChar, Separator, OverflowChar, BibSeparator));
}

FString FDTFluxParticipant::GetFormattedName(const FDTFluxParticipant& Participant, const int MaxChar,
                                             const FString& Separator, const FString& OverflowChar)
{
	return Participant.GetFormattedName(MaxChar, Separator, OverflowChar);
}

FString FDTFluxParticipant::GetConcatFormattedName(const FDTFluxParticipant& Participant, const int MaxChar,
                                                   const FString& Separator, const FString& OverflowChar,
                                                   const FString& BibSeparator)
{
	return Participant.GetConcatFormattedName(MaxChar, Separator, OverflowChar, BibSeparator);
}

FText FDTFluxParticipant::GetFormattedNameText(const FDTFluxParticipant& Participant, const int MaxChar,
                                               const FString& Separator, const FString& OverflowChar)
{
	return Participant.GetFormattedNameText(MaxChar, Separator, OverflowChar);
}

FText FDTFluxParticipant::GetConcatFormattedNameText(const FDTFluxParticipant& Participant, const int MaxChar,
                                                     const FString& Separator, const FString& OverflowChar,
                                                     const FString& BibSeparator)
{
	return Participant.GetConcatFormattedNameText(MaxChar, Separator, OverflowChar, BibSeparator);
}

FDTFluxParticipant FDTFluxParticipant::CreateFromJson(const TSharedPtr<FJsonObject>& JsonObject)
{
	if (!JsonObject.IsValid())
	{
		UE_LOG(logDTFluxCore, Error, TEXT("Cannot create participant from invalid JSON object"));
		return FDTFluxParticipant();
	}

	return FDTFluxParticipant(JsonObject);
}

FDTFluxTeamStatusUpdate::FDTFluxTeamStatusUpdate(const int InBib, const int InStatus)
	: Bib(InBib)
	  , Status(static_cast<EDTFluxParticipantStatusType>(InStatus))
{
}
