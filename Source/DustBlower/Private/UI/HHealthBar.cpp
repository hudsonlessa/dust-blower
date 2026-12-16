// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HHealthBar.h"

#include "Components/Image.h"


void UHHealthBar::UpdateBar(float Progress)
{
	UMaterialInstanceDynamic* Material = Image->GetDynamicMaterial();
	Material->SetScalarParameterValue(FName("Progress"), Progress);
}
