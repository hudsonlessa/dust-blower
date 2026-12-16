// Fill out your copyright notice in the Description page of Project Settings.


#include "HProjectile.h"

#include "HCharacter.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"


// Called when the game starts or when spawned
void AHProjectile::BeginPlay()
{
	Super::BeginPlay();

	APawn* MyInstigator = GetInstigator();
	if (!IsValid(MyInstigator))
	{
		return;
	}

	USphereComponent* SphereComponent = GetComponentByClass<USphereComponent>();
	if (!IsValid(SphereComponent))
	{
		return;
	}

	SphereComponent->OnComponentHit.AddDynamic(this, &AHProjectile::HandleHit);

	SphereComponent->IgnoreActorWhenMoving(MyInstigator, true);
	MyInstigator->MoveIgnoreActorAdd(this);

	if (!ensure(MuzzleFlashParticles))
	{
		return;
	}

	UGameplayStatics::SpawnEmitterAtLocation(this, MuzzleFlashParticles, GetActorLocation());
}

void AHProjectile::HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
                             FVector NormalImpulse, const FHitResult& Hit)
{
	if (!IsValid(OtherActor) || !OtherActor->IsA<ACharacter>())
	{
		SpawnParticlesAndDestroy(WorldImpactParticles);
		return;
	}

	AHCharacter* OtherCharacter = Cast<AHCharacter>(OtherActor);
	if (!IsValid(OtherCharacter))
	{
		return;
	}

	OtherCharacter->ChangeHealth(-Damage);

	SpawnParticlesAndDestroy(CharacterImpactParticles);
}

void AHProjectile::SpawnParticlesAndDestroy(UParticleSystem* ParticleSystem)
{
	if (!ensure(ParticleSystem))
	{
		return;
	}

	UGameplayStatics::SpawnEmitterAtLocation(this, ParticleSystem, GetActorLocation());
	Destroy();
}
