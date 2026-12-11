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
	FHitResult Aim(float Range = 10000.0f);

private:
	void DrawDebugLines(const FVector& LineStart, const FVector& LineEnd);
};
