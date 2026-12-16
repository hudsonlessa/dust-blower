// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HPickup.h"
#include "HPickup_ChangeHealth.generated.h"

class UHInteractionComponent;

UCLASS(Abstract)
class DUSTBLOWER_API AHPickup_ChangeHealth : public AHPickup
{
	GENERATED_BODY()

public:
	virtual void HandleInteraction(UHInteractionComponent* Interactor) override;

private:
	UPROPERTY(EditDefaultsOnly)
	float Amount = 0.0f;
};
