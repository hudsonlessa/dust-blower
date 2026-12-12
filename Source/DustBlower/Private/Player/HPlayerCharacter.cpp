// Fill out your copyright notice in the Description page of Project Settings.


#include "DustBlower/Public/Player/HPlayerCharacter.h"

#include "EnhancedInputComponent.h"
#include "HGameplayTags.h"
#include "ActionCommandSystem/HActionCommandSystemComponent.h"
#include "Components/HAttributesComponent.h"


// Called to bind functionality to input
void AHPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	if (ensure(Input_Move))
	{
		EIC->BindAction(Input_Move, ETriggerEvent::Triggered, this, &AHPlayerCharacter::HandleMove);
	}

	if (ensure(Input_Look))
	{
		EIC->BindAction(Input_Look, ETriggerEvent::Triggered, this, &AHPlayerCharacter::HandleLook);
	}

	if (ensure(Input_Jump))
	{
		EIC->BindAction(Input_Jump, ETriggerEvent::Started, this, &AHPlayerCharacter::HandleJump);
	}

	if (ensure(Input_Sprint))
	{
		EIC->BindAction(Input_Sprint, ETriggerEvent::Started, this, &AHPlayerCharacter::HandleSprint);
	}

	if (ensure(Input_Crouch))
	{
		EIC->BindAction(Input_Crouch, ETriggerEvent::Started, this, &AHPlayerCharacter::HandleCrouch);
	}

	if (ensure(Input_PrimaryAction))
	{
		EIC->BindAction(Input_PrimaryAction, ETriggerEvent::Started, this, &AHPlayerCharacter::HandlePrimaryAction);
	}

	if (ensure(Input_Interact))
	{
		EIC->BindAction(Input_Interact, ETriggerEvent::Started, this, &AHPlayerCharacter::HandleInteract);
	}
}

void AHPlayerCharacter::ChangeHealth(float Amount)
{
	UHAttributesComponent* AttributesComponent = GetComponentByClass<UHAttributesComponent>();
	if (!ensure(AttributesComponent))
	{
		return;
	}

	AttributesComponent->ChangeHealth(Amount);
}

void AHPlayerCharacter::HandleMove(const FInputActionInstance& ActionInstance)
{
	FRotator ControlRotation = GetControlRotation();
	ControlRotation.Pitch = 0.0f;
	ControlRotation.Roll = 0.0f;

	const FInputActionValue ActionValue = ActionInstance.GetValue();
	const FVector2D AxisValue = ActionValue.Get<FVector2D>();

	UHActionCommandSystemComponent* ACSC = GetComponentByClass<UHActionCommandSystemComponent>();
	if (IsValid(ACSC) && (AxisValue.X < 0.0f || !FMath::IsNearlyZero(AxisValue.Y)))
	{
		ACSC->UndoActionCommand(Command_Action_Movement_Sprint);
	}

	AddMovementInput(ControlRotation.Vector(), AxisValue.X);

	const FVector RightVector = ControlRotation.RotateVector(FVector::RightVector);
	AddMovementInput(RightVector, AxisValue.Y);
}

void AHPlayerCharacter::HandleLook(const FInputActionValue& ActionValue)
{
	const FVector2D Value = ActionValue.Get<FVector2D>();
	AddControllerYawInput(Value.X);
	AddControllerPitchInput(Value.Y);
}

void AHPlayerCharacter::HandleJump()
{
	UHActionCommandSystemComponent* ACSC = GetComponentByClass<UHActionCommandSystemComponent>();
	if (!IsValid(ACSC))
	{
		return;
	}

	ACSC->ExecuteActionCommand(Command_Action_Movement_Jump);
}

void AHPlayerCharacter::HandleSprint()
{
	UHActionCommandSystemComponent* ACSC = GetComponentByClass<UHActionCommandSystemComponent>();
	if (!IsValid(ACSC))
	{
		return;
	}

	ACSC->ExecuteActionCommand(Command_Action_Movement_Sprint);
}

void AHPlayerCharacter::HandleCrouch()
{
	UHActionCommandSystemComponent* ACSC = GetComponentByClass<UHActionCommandSystemComponent>();
	if (!IsValid(ACSC))
	{
		return;
	}

	ACSC->ExecuteActionCommand(Command_Action_Movement_Crouch);
}

void AHPlayerCharacter::HandlePrimaryAction()
{
	UHActionCommandSystemComponent* ACSC = GetComponentByClass<UHActionCommandSystemComponent>();
	if (!IsValid(ACSC))
	{
		return;
	}

	ACSC->ExecuteActionCommand(Command_Action_PlayAnimMontage_LaunchProjectile);
}

void AHPlayerCharacter::HandleInteract()
{
	UHActionCommandSystemComponent* ACSC = GetComponentByClass<UHActionCommandSystemComponent>();
	if (!IsValid(ACSC))
	{
		return;
	}

	ACSC->ExecuteActionCommand(Command_Action_Interact);
}

void AHPlayerCharacter::Die()
{
	USkeletalMeshComponent* MeshComponent = GetComponentByClass<USkeletalMeshComponent>();
	if (!ensure(MeshComponent))
	{
		return;
	}

	Controller->UnPossess();

	MeshComponent->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Ignore);
	MeshComponent->SetSimulatePhysics(true);

	SetLifeSpan(10.0f);
}
