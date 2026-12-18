// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/HBTTask_ExecuteActionCommand.h"

#include "AIController.h"
#include "ActionCommandSystem/HActionCommandSystemComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "HActionCommandable.h"


UHBTTask_ExecuteActionCommand::UHBTTask_ExecuteActionCommand()
{
	NodeName = "Execute ActionCommand";
}

EBTNodeResult::Type UHBTTask_ExecuteActionCommand::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIOwner = OwnerComp.GetAIOwner();
	if (!IsValid(AIOwner))
	{
		return EBTNodeResult::Failed;
	}

	IHActionCommandable* ActionCommandableOwner = AIOwner->GetPawn<IHActionCommandable>();
	if (!ActionCommandableOwner)
	{
		return EBTNodeResult::Failed;
	}

	UHActionCommandSystemComponent* ACSC = ActionCommandableOwner->GetActionCommandSystemComponent();
	if (!ensure(ACSC))
	{
		return EBTNodeResult::Failed;
	}

	ACSC->ExecuteActionCommand(ActionCommandTag);

	return Super::ExecuteTask(OwnerComp, NodeMemory);
}
