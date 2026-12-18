// Fill out your copyright notice in the Description page of Project Settings.


#include "HAIController.h"

#include "BehaviorTree/BlackboardComponent.h"

namespace
{
	const FName TargetKey = TEXT("Target");
}


FHitResult AHAIController::Aim(float Distance)
{
	const UWorld* World = GetWorld();
	check(World);

	FHitResult Hit;

	const APawn* MyPawn = GetPawn();
	if (!IsValid(MyPawn))
	{
		return Hit;
	}

	const FVector PawnLocation = MyPawn->GetActorLocation();

	const UBlackboardComponent* BlackboardComponent = GetBlackboardComponent();
	if (!ensure(BlackboardComponent))
	{
		return Hit;
	}

	const UObject* Target = BlackboardComponent->GetValueAsObject(TargetKey);
	if (!IsValid(Target))
	{
		return Hit;
	}

	const AActor* TargetActor = Cast<AActor>(Target);
	if (!IsValid(TargetActor))
	{
		return Hit;
	}

	const FVector TargetLocation = TargetActor->GetActorLocation();

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(MyPawn);

	GetWorld()->LineTraceSingleByObjectType(Hit, PawnLocation, TargetLocation, FCollisionObjectQueryParams::AllObjects,
	                                        Params);

	return Hit;
}

void AHAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!ensure(BehaviorTree))
	{
		return;
	}

	RunBehaviorTree(BehaviorTree);
}
