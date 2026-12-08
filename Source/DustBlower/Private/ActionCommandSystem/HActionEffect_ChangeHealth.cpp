// Fill out your copyright notice in the Description page of Project Settings.


#include "ActionCommandSystem/HActionEffect_ChangeHealth.h"

#include "HDamageable.h"
#include "Components/BoxComponent.h"


// Called when the game starts or when spawned
void AHActionEffect_ChangeHealth::BeginPlay()
{
	Super::BeginPlay();

	UBoxComponent* BoxComponent = GetComponentByClass<UBoxComponent>();
	if (!ensure(BoxComponent))
	{
		return;
	}

	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AHActionEffect_ChangeHealth::HandleBeginOverlap);
}

void AHActionEffect_ChangeHealth::HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                                     UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                                     bool bFromSweep,
                                                     const FHitResult& SweepResult)
{
	if (!IsValid(OtherActor))
	{
		return;
	}

	IHDamageable* DamageableActor = Cast<IHDamageable>(OtherActor);
	if (!DamageableActor)
	{
		return;
	}

	DamageableActor->ChangeHealth(Amount);
}
