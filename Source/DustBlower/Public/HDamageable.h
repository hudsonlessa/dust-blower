// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HDamageable.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UHDamageable : public UInterface
{
	GENERATED_BODY()
};

class DUSTBLOWER_API IHDamageable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void ChangeHealth(float Amount) = 0;
};
