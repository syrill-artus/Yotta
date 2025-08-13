// Fill out your copyright notice in the Description page of Project Settings.


#include "Types/Objects/UDTFluxParticipantFactory.h"

bool UDTFluxParticipantFactory::CreateParticipantFomJson(const FString& JsonString, FDTFluxParticipant& OutParticipant)
{
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
	{
		return UDTFluxParticipantFactory::CreateFromJsonCpp(JsonObject, OutParticipant);
	}
	else
	{
		OutParticipant = FDTFluxParticipant();
		return false;
	}
}

bool UDTFluxParticipantFactory::CreateFromJsonCpp(const TSharedPtr<FJsonObject> JsonObject,
                                                  FDTFluxParticipant& OutParticipant)
{
	OutParticipant = FDTFluxParticipant::CreateFromJson(JsonObject);
	return !OutParticipant.IsDefault();
}
