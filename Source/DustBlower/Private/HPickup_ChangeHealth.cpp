// Fill out your copyright notice in the Description page of Project Settings.


#include "HPickup_ChangeHealth.h"

#include "HDamageable.h"
#include "Components/HInteractionComponent.h"


void AHPickup_ChangeHealth::HandleInteraction(UHInteractionComponent* Interactor)
{
	if (!IsValid(Interactor))
	{
		return;
	}

	AActor* InteractorOwner = Interactor->GetOwner();

	IHDamageable* DamageableActor = Cast<IHDamageable>(InteractorOwner);
	if (!DamageableActor)
	{
		return;
	}

	DamageableActor->ChangeHealth(Amount);

	Super::HandleInteraction(Interactor);
}
