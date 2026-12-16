// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/HInteractionComponent.h"

#include "HInteractable.h"
#include "Player/HPlayerController.h"


// Sets default values for this component's properties
UHInteractionComponent::UHInteractionComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

// Called every frame
void UHInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                           FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const APawn* Owner = GetOwner<APawn>();
	if (!IsValid(Owner))
	{
		return;
	}

	AHPlayerController* OwnerController = Owner->GetController<AHPlayerController>();
	if (!IsValid(OwnerController))
	{
		return;
	}

	const FHitResult Hit = OwnerController->Aim(Range);
	AActor* Target = Hit.GetActor();

	AHInteractable* OldInteractable = Interactable;
	Interactable = Cast<AHInteractable>(Target);

	if (OldInteractable == Interactable)
	{
		return;
	}

	if (IsValid(OldInteractable))
	{
		OldInteractable->Blur();
	}

	if (!IsValid(Interactable))
	{
		return;
	}

	Interactable->Focus();
}

void UHInteractionComponent::Interact()
{
	if (!IsValid(Interactable))
	{
		return;
	}

	Interactable->HandleInteraction(this);
}
