// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "HAimCapable.h"
#include "GameFramework/PlayerController.h"
#include "HPlayerController.generated.h"

UCLASS()
class DUSTBLOWER_API AHPlayerController : public APlayerController, public IGenericTeamAgentInterface,
                                          public IHAimCapable
{
	GENERATED_BODY()

public:
	FORCEINLINE virtual FGenericTeamId GetGenericTeamId() const override
	{
		return TeamId;
	}

	virtual FHitResult Aim(float Range = 10000.0f) override;

protected:
	virtual void OnPossess(APawn* InPawn) override;

private:
	UPROPERTY(EditDefaultsOnly)
	FGenericTeamId TeamId;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> HUDClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> HUD;

	void CreateHUD();

	void DeleteHUD();

	void DrawDebugLines(const FVector& LineStart, const FVector& LineEnd);
};
