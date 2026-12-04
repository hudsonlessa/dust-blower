// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HActionCommand.h"
#include "HActionCommand_LaunchProjectile.generated.h"

UCLASS(Abstract, Blueprintable)
class DUSTBLOWER_API UHActionCommand_LaunchProjectile : public UHActionCommand
{
	GENERATED_BODY()

public:
	virtual void Execute(AActor* Instigator) override;

private:
	UPROPERTY(EditDefaultsOnly)
	FName SocketToLaunchFrom;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AActor> ProjectileClass;

	void DrawDebugLines(const FVector& LineStart, const FVector& LineEnd);
};
