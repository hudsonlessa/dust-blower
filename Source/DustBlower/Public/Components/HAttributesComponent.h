// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HAttributesComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedSignature, float, Health, float, MaxHealth);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DUSTBLOWER_API UHAttributesComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	FORCEINLINE float GetMaxHealth()
	{
		return MaxHealth;
	}

	FORCEINLINE float GetHealth()
	{
		return Health;
	}

	FORCEINLINE float GetDamage()
	{
		return Damage;
	}

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnHealthChangedSignature OnHealthChanged;

	void ChangeHealth(float Amount);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly)
	float MaxHealth = 0.0f;

	float Health = 0.0f;

	UPROPERTY(EditDefaultsOnly)
	float Damage = 0.0f;
};
