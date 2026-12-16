// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HGameplayTags.h"
#include "HInteractable.h"
#include "HDoor.generated.h"

class UTimelineComponent;

UCLASS()
class DUSTBLOWER_API AHDoor : public AHInteractable
{
	GENERATED_BODY()

public:
	AHDoor();

	virtual void HandleInteraction(UHInteractionComponent* Interactor) override;

protected:
	virtual void BeginPlay() override;

private:
	FRotator InitialRotation;

	FGameplayTag StatusTag = Interactable_Status_Closed;

	UPROPERTY(EditDefaultsOnly)
	float SwingSpeed = 1.0f;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UCurveFloat> Curve;

	UPROPERTY()
	TObjectPtr<UTimelineComponent> TimelineComponent;

	UFUNCTION()
	void HandleTimelineProgress(float Progress);

	UFUNCTION()
	void HandleTimelineFinish();
};
