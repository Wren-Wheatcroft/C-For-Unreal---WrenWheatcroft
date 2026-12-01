// Fill out your copyright notice in the Description page of Project Settings.

#include "MainUiWidget.h"
#include "Components/ProgressBar.h"


void UMainUiWidget::UpdateHealthBar(float newHealthRatio)
{
	if (HealthBar)
		HealthBar->SetPercent(newHealthRatio);
}