// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainUiWidget.generated.h"

/**
 * 
 */
class UProgressBar;
UCLASS(Abstract)
class BLASTER_API UMainUiWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

public:
	UFUNCTION(BlueprintCallable)
	void UpdateHealthBar(float newHealthRatio);
};
