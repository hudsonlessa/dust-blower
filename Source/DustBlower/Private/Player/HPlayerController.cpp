// Fill out your copyright notice in the Description page of Project Settings.


#include "DustBlower/Public/Player/HPlayerController.h"

#include "HDebugCVars.h"
#include "Blueprint/UserWidget.h"


void AHPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	DeleteHUD();
	CreateHUD();
}

FHitResult AHPlayerController::Aim(float Range)
{
	FVector Location;
	FVector Direction;

	int32 ScreenWidth;
	int32 ScreenHeight;
	GetViewportSize(ScreenWidth, ScreenHeight);

	DeprojectScreenPositionToWorld(ScreenWidth / 2, ScreenHeight / 2, Location, Direction);

	const FVector LineStart = Location;
	const FVector LineEnd = LineStart + Direction * Range;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	const UWorld* World = GetWorld();
	check(World);

	FHitResult Hit;
	GetWorld()->LineTraceSingleByObjectType(Hit, LineStart, LineEnd, FCollisionObjectQueryParams::AllObjects, Params);

	DrawDebugLines(LineStart, LineEnd);

	return Hit;
}

void AHPlayerController::CreateHUD()
{
	if (!ensure(HUDClass))
	{
		return;
	}

	HUD = CreateWidget<UUserWidget>(this, HUDClass);
	if (!IsValid(HUD))
	{
		return;
	}

	HUD->AddToViewport();
}

void AHPlayerController::DeleteHUD()
{
	if (!IsValid(HUD))
	{
		return;
	}

	HUD->RemoveFromViewport();
	HUD = nullptr;
}

void AHPlayerController::DrawDebugLines(const FVector& LineStart, const FVector& LineEnd)
{
#if WITH_EDITOR
	if (!CVarDrawDebugLines.GetValueOnGameThread())
	{
		UE_LOG(LogTemp, Display, TEXT("Debug lines drawing disabled via cvar 'CVarDrawDebugLines'"));
		return;
	}

	UWorld* World = GetWorld();
	check(World);

	DrawDebugLine(World, LineStart, LineEnd, FColor::Red, false, 1.0f);
#endif
}
