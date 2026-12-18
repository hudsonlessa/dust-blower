// Fill out your copyright notice in the Description page of Project Settings.


#include "HCharacter.h"

#include "Components/HAttributesComponent.h"


// Sets default values
AHCharacter::AHCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

UHActionCommandSystemComponent* AHCharacter::GetActionCommandSystemComponent()
{
	return GetComponentByClass<UHActionCommandSystemComponent>();
}

void AHCharacter::ChangeHealth(float Amount)
{
	UHAttributesComponent* AttributesComponent = GetComponentByClass<UHAttributesComponent>();
	if (!ensure(AttributesComponent))
	{
		return;
	}

	AttributesComponent->ChangeHealth(Amount);
}

void AHCharacter::Die()
{
	USkeletalMeshComponent* MeshComponent = GetComponentByClass<USkeletalMeshComponent>();
	if (!ensure(MeshComponent))
	{
		return;
	}

	if (!IsValid(Controller))
	{
		return;
	}

	Controller->UnPossess();

	MeshComponent->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	MeshComponent->SetSimulatePhysics(true);

	SetLifeSpan(10.0f);
}

// Called when the game starts or when spawned
void AHCharacter::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AHCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AHCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
