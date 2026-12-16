// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HInteractable.generated.h"

class UHInteractionComponent;

DECLARE_MULTICAST_DELEGATE(FOnFocusSignature);
DECLARE_MULTICAST_DELEGATE(FOnBlurSignature);
DECLARE_MULTICAST_DELEGATE(FOnInteractionSignature);

UCLASS()
class DUSTBLOWER_API AHInteractable : public AActor
{
	GENERATED_BODY()

public:
	FOnFocusSignature OnFocus;

	FOnBlurSignature OnBlur;

	FOnInteractionSignature OnInteraction;

	void Focus();

	void Blur();

	virtual void HandleInteraction(UHInteractionComponent* Interactor);
};
