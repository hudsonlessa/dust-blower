// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HHealthBar.generated.h"

class UImage;

UCLASS()
class DUSTBLOWER_API UHHealthBar : public UUserWidget
{
	GENERATED_BODY()

public:
	void UpdateBar(float Progress);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image;
};
