// Fill out your copyright notice in the Description page of Project Settings.


#include "HPickup.h"


void AHPickup::HandleInteraction(UHInteractionComponent* Interactor)
{
	Super::HandleInteraction(Interactor);

	Destroy();
}
