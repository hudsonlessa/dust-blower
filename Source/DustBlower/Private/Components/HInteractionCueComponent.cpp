// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/HInteractionCueComponent.h"

#include "HInteractable.h"
#include "UI/HInteractionCue.h"


// Called when the game starts
void UHInteractionCueComponent::BeginPlay()
{
	Super::BeginPlay();

	AHInteractable* Owner = GetOwner<AHInteractable>();
	if (!IsValid(Owner))
	{
		return;
	}

	Owner->OnFocus.AddUObject(this, &UHInteractionCueComponent::HandleOwnerFocus);
	Owner->OnBlur.AddUObject(this, &UHInteractionCueComponent::HandleOwnerBlur);
	Owner->OnInteraction.AddUObject(this, &UHInteractionCueComponent::HandleOwnerInteraction);

	UpdateCurrentCueText();
}

void UHInteractionCueComponent::HandleOwnerFocus()
{
	SetVisibility(true);
}

void UHInteractionCueComponent::HandleOwnerBlur()
{
	SetVisibility(false);
}

void UHInteractionCueComponent::HandleOwnerInteraction()
{
	UpdateCurrentCueText();
}

void UHInteractionCueComponent::UpdateCurrentCueText()
{
	UUserWidget* MyWidget = GetWidget();
	if (!ensure(MyWidget))
	{
		return;
	}

	UHInteractionCue* InteractionCue = Cast<UHInteractionCue>(MyWidget);
	if (!IsValid(InteractionCue))
	{
		return;
	}

	if (!ensure(!CueTexts.IsEmpty()))
	{
		return;
	}

	CurrentCueTextIndex = (CurrentCueTextIndex + 1) % CueTexts.Num();

	if (!CueTexts.IsValidIndex(CurrentCueTextIndex))
	{
		return;
	}

	InteractionCue->UpdateText(CueTexts[CurrentCueTextIndex]);
}
