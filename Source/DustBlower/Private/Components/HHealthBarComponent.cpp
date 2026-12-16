// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/HHealthBarComponent.h"

#include "Components/HAttributesComponent.h"
#include "UI/HHealthBar.h"


// Sets default values for this component's properties
UHHealthBarComponent::UHHealthBarComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHHealthBarComponent::BeginPlay()
{
	Super::BeginPlay();

	const AActor* Owner = GetOwner();
	if (!IsValid(Owner))
	{
		return;
	}

	UHAttributesComponent* AttributesComponent = Owner->GetComponentByClass<UHAttributesComponent>();
	if (!ensure(AttributesComponent))
	{
		return;
	}

	AttributesComponent->OnHealthChanged.AddDynamic(this, &UHHealthBarComponent::HandleHealthChange);
}

void UHHealthBarComponent::HandleHealthChange(float Health, float MaxHealth)
{
	if (FMath::IsNearlyEqual(Health, MaxHealth) || FMath::IsNearlyZero(Health))
	{
		SetVisibility(false);
		return;
	}

	SetVisibility(true);

	UUserWidget* MyWidget = GetWidget();
	if (!ensure(MyWidget))
	{
		return;
	}

	UHHealthBar* HealthBar = Cast<UHHealthBar>(MyWidget);
	if (!IsValid(HealthBar))
	{
		return;
	}

	const float NewProgress = FMath::SafeDivide(Health, MaxHealth);
	HealthBar->UpdateBar(NewProgress);
}
