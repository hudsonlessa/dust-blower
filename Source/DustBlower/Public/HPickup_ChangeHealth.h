// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HPickup.h"
#include "HPickup_ChangeHealth.generated.h"

UCLASS(Abstract)
class DUSTBLOWER_API AHPickup_ChangeHealth : public AHPickup
{
	GENERATED_BODY()

protected:
	virtual void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                                UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                                const FHitResult& SweepResult) override;

private:
	UPROPERTY(EditDefaultsOnly)
	float Amount = 0.0f;
};
