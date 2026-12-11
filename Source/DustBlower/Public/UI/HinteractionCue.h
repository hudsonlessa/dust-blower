// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HinteractionCue.generated.h"

class UTextBlock;

UCLASS()
class DUSTBLOWER_API UHinteractionCue : public UUserWidget
{
	GENERATED_BODY()

public:
	void UpdateText(FText Cue);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextBlock;
};
