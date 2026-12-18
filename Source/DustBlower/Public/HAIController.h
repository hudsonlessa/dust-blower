// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "HAimCapable.h"
#include "HAIController.generated.h"

UCLASS()
class DUSTBLOWER_API AHAIController : public AAIController, public IHAimCapable
{
	GENERATED_BODY()

public:
	FORCEINLINE virtual FGenericTeamId GetGenericTeamId() const override
	{
		return TeamId;
	}

	virtual FHitResult Aim(float Distance = 10000.0f) override;

protected:
	virtual void OnPossess(APawn* InPawn) override;

private:
	UPROPERTY(EditDefaultsOnly)
	FGenericTeamId TeamId;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UBehaviorTree> BehaviorTree;
};
