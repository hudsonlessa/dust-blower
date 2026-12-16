// Fill out your copyright notice in the Description page of Project Settings.


#include "HAIController.h"


void AHAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!ensure(BehaviorTree))
	{
		return;
	}

	RunBehaviorTree(BehaviorTree);
}
