// Fill out your copyright notice in the Description page of Project Settings.


#include "ActionCommandSystem/HActionCommand_Interact.h"

#include "Components/HInteractionComponent.h"


void UHActionCommand_Interact::Execute(AActor* Instigator)
{
	Super::Execute(Instigator);

	if (!IsValid(Instigator))
	{
		return;
	}

	UHInteractionComponent* InteractionComponent = Instigator->FindComponentByClass<UHInteractionComponent>();
	if (!ensure(InteractionComponent))
	{
		return;
	}

	InteractionComponent->Interact();
}
