// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/HBTService_FindTarget.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AIPerceptionComponent.h"


UHBTService_FindTarget::UHBTService_FindTarget()
{
	NodeName = "Find Target";
}

void UHBTService_FindTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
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
	if (IsValid(Value))
	{
		return;
	}

	UAIPerceptionComponent* PerceptionComponent = AIOwner->GetComponentByClass<UAIPerceptionComponent>();
	if (!ensure(PerceptionComponent))
	{
		return;
	}

	TArray<AActor*> TargetCandidates;
	PerceptionComponent->GetPerceivedHostileActors(TargetCandidates);

	APawn* Pawn = AIOwner->GetPawn();
	if (!IsValid(Pawn))
	{
		return;
	}

	float DistanceToNearestActor = 0.0f;

	AActor* NearestActor = UGameplayStatics::FindNearestActor(Pawn->GetActorLocation(), TargetCandidates,
	                                                          DistanceToNearestActor);
	if (!IsValid(NearestActor))
	{
		return;
	}

	BlackboardComponent->SetValueAsObject(GetSelectedBlackboardKey(), NearestActor);
}
