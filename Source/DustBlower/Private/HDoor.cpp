// Fill out your copyright notice in the Description page of Project Settings.


#include "HDoor.h"

#include "Components/TimelineComponent.h"
#include "Components/WidgetComponent.h"
#include "UI/HinteractionCue.h"


AHDoor::AHDoor()
{
	TimelineComponent = CreateDefaultSubobject<UTimelineComponent>(TEXT("Timeline"));
}

void AHDoor::HandleInteraction(UHInteractionComponent* Interactor)
{
	if (!ensure(TimelineComponent) || TimelineComponent->IsPlaying())
	{
		return;
	}

	SetActorEnableCollision(false);

	if (StatusTag == Interactable_Status_Closed)
	{
		TimelineComponent->PlayFromStart();
		return;
	}

	TimelineComponent->ReverseFromEnd();
}

void AHDoor::BeTargeted()
{
	UWidgetComponent* WidgetComponent = GetComponentByClass<UWidgetComponent>();
	if (!ensure(WidgetComponent))
	{
		return;
	}

	WidgetComponent->SetVisibility(true);
}

void AHDoor::BeUntargeted()
{
	UWidgetComponent* WidgetComponent = GetComponentByClass<UWidgetComponent>();
	if (!ensure(WidgetComponent))
	{
		return;
	}

	WidgetComponent->SetVisibility(false);
}

void AHDoor::BeginPlay()
{
	Super::BeginPlay();

	InitialRotation = GetActorRotation();

	UpdateInteractionCueText();

	if (!ensure(TimelineComponent) || !ensure(Curve))
	{
		return;
	}

	FOnTimelineFloat OnTimelineFloat;
	OnTimelineFloat.BindDynamic(this, &AHDoor::HandleTimelineProgress);
	TimelineComponent->AddInterpFloat(Curve, OnTimelineFloat);

	FOnTimelineEvent OnTimelineEvent;
	OnTimelineEvent.BindDynamic(this, &AHDoor::HandleTimelineFinish);
	TimelineComponent->SetTimelineFinishedFunc(OnTimelineEvent);

	TimelineComponent->SetPlayRate(SwingSpeed);
	TimelineComponent->SetLooping(false);
}

void AHDoor::HandleTimelineProgress(float Progress)
{
	const float NewYaw = InitialRotation.Yaw + 90.0f * Progress;
	const FRotator NewRotation = FRotator(0.0f, NewYaw, 0.0f);
	SetActorRotation(NewRotation);
}

void AHDoor::HandleTimelineFinish()
{
	UpdateInteractionCueText();
	SetActorEnableCollision(true);

	if (StatusTag == Interactable_Status_Closed)
	{
		StatusTag = Interactable_Status_Open;
		return;
	}

	StatusTag = Interactable_Status_Closed;
}

void AHDoor::UpdateInteractionCueText()
{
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
