// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HInteractable.h"
#include "HPickup.generated.h"

class UHInteractionComponent;

UCLASS(Abstract)
class DUSTBLOWER_API AHPickup : public AHInteractable
{
	GENERATED_BODY()

public:
	virtual void HandleInteraction(UHInteractionComponent* Interactor) override;
};
