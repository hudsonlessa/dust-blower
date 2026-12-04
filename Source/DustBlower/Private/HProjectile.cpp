// Fill out your copyright notice in the Description page of Project Settings.


#include "HProjectile.h"

#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"


// Sets default values
AHProjectile::AHProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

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

// Called every frame
void AHProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AHProjectile::HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
                             FVector NormalImpulse, const FHitResult& Hit)
{
	if (IsValid(OtherActor) && OtherActor->IsA<ACharacter>())
	{
		SpawnParticlesAndDestroy(CharacterImpactParticles);
		return;
	}

	SpawnParticlesAndDestroy(WorldImpactParticles);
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
