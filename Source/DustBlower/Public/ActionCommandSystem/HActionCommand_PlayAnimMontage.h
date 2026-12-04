// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HActionCommand.h"
#include "HActionCommand_PlayAnimMontage.generated.h"

UCLASS(Abstract, Blueprintable)
class DUSTBLOWER_API UHActionCommand_PlayAnimMontage : public UHActionCommand
{
	GENERATED_BODY()

public:
	virtual void Execute(AActor* Instigator) override;

private:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> AnimMontage;

	UPROPERTY(EditDefaultsOnly)
	FGameplayTag FollowUpActionCommandTag;
};
