// Fill out your copyright notice in the Description page of Project Settings.


#include "HInteractable.h"


void AHInteractable::Focus()
{
	OnFocus.Broadcast();
}

void AHInteractable::Blur()
{
	OnBlur.Broadcast();
}

void AHInteractable::HandleInteraction(UHInteractionComponent* Interactor)
{
	OnInteraction.Broadcast();
}
