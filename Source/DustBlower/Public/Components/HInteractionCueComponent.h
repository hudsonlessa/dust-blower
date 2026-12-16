// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "HInteractionCueComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DUSTBLOWER_API UHInteractionCueComponent : public UWidgetComponent
{
	GENERATED_BODY()

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly)
	TArray<FText> CueTexts;

	int8 CurrentCueTextIndex = -1;

	void HandleOwnerFocus();

	void HandleOwnerBlur();

	void HandleOwnerInteraction();

	void UpdateCurrentCueText();
};
