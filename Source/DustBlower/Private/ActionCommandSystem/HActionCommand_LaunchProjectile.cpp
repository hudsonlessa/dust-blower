// Fill out your copyright notice in the Description page of Project Settings.


#include "ActionCommandSystem/HActionCommand_LaunchProjectile.h"

#include "Player/HPlayerController.h"


static const auto CVarDrawDebugLines = IConsoleManager::Get().FindTConsoleVariableDataBool(TEXT("h.DrawDebugLines"));

void UHActionCommand_LaunchProjectile::Execute(AActor* Instigator)
{
	Super::Execute(Instigator);

	if (!IsValid(Instigator))
	{
		return;
	}

	APawn* InstigatorPawn = Cast<APawn>(Instigator);
	if (!IsValid(InstigatorPawn))
	{
		return;
	}

	AHPlayerController* InstigatorController = InstigatorPawn->GetController<AHPlayerController>();
	if (!IsValid(InstigatorController))
	{
		return;
	}

	const FVector TargetLocation = InstigatorController->Aim();

	const USkeletalMeshComponent* InstigatorMesh = Instigator->GetComponentByClass<USkeletalMeshComponent>();
	if (!IsValid(InstigatorMesh))
	{
		return;
	}

	const FVector SpawnLocation = InstigatorMesh->GetSocketLocation(SocketToLaunchFrom);

	const FVector LaunchDirection = (TargetLocation - SpawnLocation).GetSafeNormal();
	const FRotator SpawnRotation = LaunchDirection.Rotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Instigator = InstigatorPawn;

	UWorld* World = GetWorld();
	check(World);

	if (!ensure(ProjectileClass))
	{
		return;
	}

	World->SpawnActor<AActor>(ProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);

	DrawDebugLines(SpawnLocation, SpawnLocation + LaunchDirection * 10000.0f);
}

void UHActionCommand_LaunchProjectile::DrawDebugLines(const FVector& LineStart, const FVector& LineEnd)
{
#if WITH_EDITOR
	if (!CVarDrawDebugLines && CVarDrawDebugLines->GetValueOnGameThread())
	{
		UE_LOG(LogTemp, Display, TEXT("Debug lines drawing disabled via cvar 'CVarDrawDebugLines'"));
		return;
	}

	const UWorld* World = GetWorld();
	check(World);

	DrawDebugLine(World, LineStart, LineEnd, FColor::Blue, false, 1.0f);
#endif
}
