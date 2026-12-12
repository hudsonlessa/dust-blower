// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/HAttributesComponent.h"

#include "HGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Player/HPlayerCharacter.h"


// Called when the game starts
void UHAttributesComponent::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;
	OnHealthChanged.Broadcast(Health, MaxHealth);
}

void UHAttributesComponent::ChangeHealth(float Amount)
{
	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(Health, MaxHealth);

	if (!FMath::IsNearlyZero(Health))
	{
		return;
	}

	AHPlayerCharacter* Owner = GetOwner<AHPlayerCharacter>();
	if (!IsValid(Owner))
	{
		return;
	}

	AHGameModeBase* GM = Cast<AHGameModeBase>(UGameplayStatics::GetGameMode(this));
	check(GM);

	GM->HandleActorDeath(Owner);

	Owner->Die();
}
