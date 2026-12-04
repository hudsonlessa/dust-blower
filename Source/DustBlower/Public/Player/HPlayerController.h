// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "HPlayerController.generated.h"

UCLASS()
class DUSTBLOWER_API AHPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	FVector Aim();

private:
	float AimDistance = 10000.0f;

	void DrawDebugLines(const FVector& LineStart, const FVector& LineEnd);
};
