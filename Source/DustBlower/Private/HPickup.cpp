// Fill out your copyright notice in the Description page of Project Settings.


#include "HPickup.h"

#include "UI/HinteractionCue.h"
#include "Components/WidgetComponent.h"


void AHPickup::BeginPlay()
{
	Super::BeginPlay();

	UWidgetComponent* WidgetComponent = GetComponentByClass<UWidgetComponent>();
	if (!ensure(WidgetComponent))
	{
		return;
	}

	UUserWidget* Widget = WidgetComponent->GetWidget();
	if (!ensure(Widget))
	{
		return;
	}

	UHinteractionCue* InteractionCue = Cast<UHinteractionCue>(Widget);
	if (!IsValid(InteractionCue))
	{
		return;
	}

	InteractionCue->UpdateText(Cue);
}

void AHPickup::BeTargeted()
{
	UWidgetComponent* WidgetComponent = GetComponentByClass<UWidgetComponent>();
	if (!ensure(WidgetComponent))
	{
		return;
	}

	WidgetComponent->SetVisibility(true);
}

void AHPickup::BeUntargeted()
{
	UWidgetComponent* WidgetComponent = GetComponentByClass<UWidgetComponent>();
	if (!ensure(WidgetComponent))
	{
		return;
	}

	WidgetComponent->SetVisibility(false);
}

void AHPickup::HandleInteraction(UHInteractionComponent* Interactor)
{
	Destroy();
}
