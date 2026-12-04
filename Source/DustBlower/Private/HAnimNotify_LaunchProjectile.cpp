// Fill out your copyright notice in the Description page of Project Settings.


#include "HAnimNotify_LaunchProjectile.h"

#include "ActionCommandSystem/HActionCommandSystemComponent.h"


void UHAnimNotify_LaunchProjectile::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                           const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp))
	{
		return;
	}

	AActor* Owner = MeshComp->GetOwner();
	if (!IsValid(Owner))
	{
		return;
	}

	UHActionCommandSystemComponent* ACSC = Owner->GetComponentByClass<UHActionCommandSystemComponent>();
	if (!IsValid(ACSC))
	{
		return;
	}

	ACSC->ExecutePendingActionCommand();
}
