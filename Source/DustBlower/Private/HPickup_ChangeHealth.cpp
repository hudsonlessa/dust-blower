// Fill out your copyright notice in the Description page of Project Settings.


#include "HPickup_ChangeHealth.h"

#include "HDamageable.h"


void AHPickup_ChangeHealth::HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                               UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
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

	Super::HandleBeginOverlap(OverlappedComponent, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
}
