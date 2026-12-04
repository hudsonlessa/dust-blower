// Fill out your copyright notice in the Description page of Project Settings.


#include "ActionCommandSystem/HActionCommand_PlayAnimMontage.h"

#include "ActionCommandSystem/HActionCommandSystemComponent.h"

void UHActionCommand_PlayAnimMontage::Execute(AActor* Instigator)
{
	Super::Execute(Instigator);

	APawn* InstigatorPawn = Cast<APawn>(Instigator);
	if (!IsValid(InstigatorPawn))
	{
		return;
	}

	const USkeletalMeshComponent* InstigatorMesh = Instigator->GetComponentByClass<USkeletalMeshComponent>();
	if (!IsValid(InstigatorMesh))
	{
		return;
	}

	UAnimInstance* InstigatorAnimInstance = InstigatorMesh->GetAnimInstance();
	if (!IsValid(InstigatorAnimInstance))
	{
		return;
	}

	UHActionCommandSystemComponent* ACSC = Instigator->GetComponentByClass<UHActionCommandSystemComponent>();
	if (!IsValid(ACSC))
	{
		return;
	}

	ACSC->SetPendingActionCommandTag(FollowUpActionCommandTag);

	if (!ensure(AnimMontage))
	{
		return;
	}

	InstigatorAnimInstance->Montage_Play(AnimMontage);
}
