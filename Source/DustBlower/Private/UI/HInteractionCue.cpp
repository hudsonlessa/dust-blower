// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HInteractionCue.h"

#include "Components/TextBlock.h"

void UHInteractionCue::UpdateText(FText Cue)
{
	if (!ensure(TextBlock))
	{
		return;
	}

	TextBlock->SetText(Cue);
}
