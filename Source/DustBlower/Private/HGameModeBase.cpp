// Fill out your copyright notice in the Description page of Project Settings.


#include "HGameModeBase.h"

#include "Player/HPlayerCharacter.h"


void AHGameModeBase::HandleActorDeath(AActor* Actor)
{
	const AHPlayerCharacter* PlayerCharacter = Cast<AHPlayerCharacter>(Actor);
	if (!IsValid(PlayerCharacter))
	{
		return;
	}

	FTimerHandle RespawnDelayTimerHandle;
	const FTimerDelegate RespawnTimerDelegate = FTimerDelegate::CreateUObject(
		this, &AHGameModeBase::RespawnPlayerCharacter, PlayerCharacter->GetController());

	GetWorldTimerManager().SetTimer(RespawnDelayTimerHandle, RespawnTimerDelegate, PlayerCharacterRespawnDelay, false);
}

void AHGameModeBase::RespawnPlayerCharacter(AController* Controller)
{
	if (!ensure(Controller))
	{
		return;
	}

	RestartPlayer(Controller);
}
