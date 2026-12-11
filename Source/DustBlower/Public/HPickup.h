// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HInteractable.h"
#include "GameFramework/Actor.h"
#include "HPickup.generated.h"

UCLASS(Abstract)
class DUSTBLOWER_API AHPickup : public AActor, public IHInteractable
{
	GENERATED_BODY()

public:
	virtual void BeTargeted() override;

	virtual void BeUntargeted() override;

	virtual void HandleInteraction(UHInteractionComponent* Interactor) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly)
	FText Cue;
};
