// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HActionCommand.h"
#include "HActionCommand_Interact.generated.h"

UCLASS(Abstract, Blueprintable)
class DUSTBLOWER_API UHActionCommand_Interact : public UHActionCommand
{
	GENERATED_BODY()

public:
	virtual void Execute(AActor* Instigator) override;
};
