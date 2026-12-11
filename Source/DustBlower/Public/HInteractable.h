// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HInteractable.generated.h"

class UHInteractionComponent;

// This class does not need to be modified.
UINTERFACE()
class UHInteractable : public UInterface
{
	GENERATED_BODY()
};

class DUSTBLOWER_API IHInteractable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void BeTargeted() = 0;

	virtual void BeUntargeted() = 0;

	virtual void HandleInteraction(UHInteractionComponent* Interactor) = 0;
};
