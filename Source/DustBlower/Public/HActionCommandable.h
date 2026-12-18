// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActionCommandSystem/HActionCommandSystemComponent.h"
#include "UObject/Interface.h"
#include "HActionCommandable.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UHActionCommandable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class DUSTBLOWER_API IHActionCommandable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual UHActionCommandSystemComponent* GetActionCommandSystemComponent() = 0;
};
