// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HDamageable.h"
#include "HActionCommandable.h"
#include "GameFramework/Character.h"
#include "HCharacter.generated.h"

UCLASS()
class DUSTBLOWER_API AHCharacter : public ACharacter, public IHActionCommandable, public IHDamageable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AHCharacter();

	virtual UHActionCommandSystemComponent* GetActionCommandSystemComponent() override;

	virtual void ChangeHealth(float Amount) override;

	void Die();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
