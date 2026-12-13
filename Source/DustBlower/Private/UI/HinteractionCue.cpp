// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HinteractionCue.h"

#include "Components/TextBlock.h"

void UHinteractionCue::UpdateText(FText Cue)
{
	if (!ensure(TextBlock))
	{
		return;
	}

	TextBlock->SetText(Cue);
}
