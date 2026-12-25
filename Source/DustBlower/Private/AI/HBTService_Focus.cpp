// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/HBTService_Focus.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UHBTService_Focus::UHBTService_Focus()
{
	NodeName = "Set focus";
}

void UHBTService_Focus::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AAIController* AIOwner = OwnerComp.GetAIOwner();
	if (!IsValid(AIOwner))
	{
		return;
	}

	UBlackboardComponent* BlackboardComponent = AIOwner->GetBlackboardComponent();
	if (!ensure(BlackboardComponent))
	{
		return;
	}

	UObject* Value = BlackboardComponent->GetValueAsObject(GetSelectedBlackboardKey());
	if (!IsValid(Value))
	{
		return;
	}

	AActor* Actor = Cast<AActor>(Value);
	if (!IsValid(Actor))
	{
		return;
	}

	AIOwner->SetFocus(Actor);
}
