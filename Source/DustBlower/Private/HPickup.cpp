// Fill out your copyright notice in the Description page of Project Settings.


#include "HPickup.h"

#include "Components/BoxComponent.h"


// Called when the game starts or when spawned
void AHPickup::BeginPlay()
{
	Super::BeginPlay();

	UStaticMeshComponent* MeshComponent = GetComponentByClass<UStaticMeshComponent>();
	if (!ensure(MeshComponent))
	{
		return;
	}

	MeshComponent->OnComponentBeginOverlap.AddDynamic(this, &AHPickup::HandleBeginOverlap);
}

void AHPickup::HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                  const FHitResult& SweepResult)
{
	Destroy();
}
