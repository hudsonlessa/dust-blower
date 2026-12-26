// Fill out your copyright notice in the Description page of Project Settings.


#include "HInteractable.h"


void AHInteractable::Focus()
{
	OnFocus.Broadcast();

	UStaticMeshComponent* MeshComponent = GetComponentByClass<UStaticMeshComponent>();
	if (!ensure(MeshComponent))
	{
		return;
	}

	MeshComponent->SetRenderCustomDepth(true);
}

void AHInteractable::Blur()
{
	OnBlur.Broadcast();

	UStaticMeshComponent* MeshComponent = GetComponentByClass<UStaticMeshComponent>();
	if (!ensure(MeshComponent))
	{
		return;
	}

	MeshComponent->SetRenderCustomDepth(false);
}

void AHInteractable::HandleInteraction(UHInteractionComponent* Interactor)
{
	OnInteraction.Broadcast();
}
