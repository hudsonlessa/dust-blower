// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/HPlayerEnvQueryContext.h"

#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Actor.h"
#include "Kismet/GameplayStatics.h"


void UHPlayerEnvQueryContext::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	Super::ProvideContext(QueryInstance, ContextData);

	const UObject* Owner = QueryInstance.Owner.Get();
	if (!IsValid(Owner))
	{
		return;
	}

	const AActor* PlayerActor = UGameplayStatics::GetPlayerPawn(Owner, 0);
	if (!IsValid(PlayerActor))
	{
		return;
	}

	UEnvQueryItemType_Actor::SetContextHelper(ContextData, PlayerActor);
}
