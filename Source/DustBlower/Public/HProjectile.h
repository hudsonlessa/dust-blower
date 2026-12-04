// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HProjectile.generated.h"

UCLASS()
class DUSTBLOWER_API AHProjectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHProjectile();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UParticleSystem> MuzzleFlashParticles;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UParticleSystem> CharacterImpactParticles;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UParticleSystem> WorldImpactParticles;

	UFUNCTION()
	void HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	               FVector NormalImpulse, const FHitResult& Hit);

	void SpawnParticlesAndDestroy(UParticleSystem* ParticleSystem);
};
