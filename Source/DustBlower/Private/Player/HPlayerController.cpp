// Fill out your copyright notice in the Description page of Project Settings.


#include "DustBlower/Public/Player/HPlayerController.h"

#include "HDebugCVars.h"


FVector AHPlayerController::Aim()
{
	FVector Location;
	FVector Direction;

	int32 ScreenWidth;
	int32 ScreenHeight;
	GetViewportSize(ScreenWidth, ScreenHeight);

	DeprojectScreenPositionToWorld(ScreenWidth / 2, ScreenHeight / 2, Location, Direction);

	const FVector LineStart = Location;
	const FVector LineEnd = LineStart + Direction * AimDistance;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	const UWorld* World = GetWorld();
	check(World);

	FHitResult Hit;
	GetWorld()->LineTraceSingleByChannel(Hit, LineStart, LineEnd, ECC_Visibility, Params);

	DrawDebugLines(LineStart, LineEnd);

	const FVector TargetLocation = Hit.bBlockingHit ? Hit.ImpactPoint : LineEnd;
	return TargetLocation;
}

// TODO: DRY
AActor* AHPlayerController::TargetActor()
{
	FVector Location;
	FVector Direction;

	int32 ScreenWidth;
	int32 ScreenHeight;
	GetViewportSize(ScreenWidth, ScreenHeight);

	DeprojectScreenPositionToWorld(ScreenWidth / 2, ScreenHeight / 2, Location, Direction);

	const FVector LineStart = Location;
	const FVector LineEnd = LineStart + Direction * TargetActorDistance;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	const UWorld* World = GetWorld();
	check(World);

	FHitResult Hit;
	GetWorld()->LineTraceSingleByChannel(Hit, LineStart, LineEnd, ECC_Visibility, Params);

	DrawDebugLines(LineStart, LineEnd);

	return Hit.GetActor();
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
