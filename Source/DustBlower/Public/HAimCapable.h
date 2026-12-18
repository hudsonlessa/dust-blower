// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HAimCapable.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UHAimCapable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class DUSTBLOWER_API IHAimCapable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual FHitResult Aim(float Distance = 10000.0f) = 0;
};
