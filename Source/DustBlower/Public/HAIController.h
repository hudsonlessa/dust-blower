// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "HAIController.generated.h"

UCLASS()
class DUSTBLOWER_API AHAIController : public AAIController
{
	GENERATED_BODY()

public:
	FORCEINLINE virtual FGenericTeamId GetGenericTeamId() const override
	{
		return TeamId;
	}

protected:
	virtual void OnPossess(APawn* InPawn) override;

private:
	UPROPERTY(EditDefaultsOnly)
	FGenericTeamId TeamId;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UBehaviorTree> BehaviorTree;
};
