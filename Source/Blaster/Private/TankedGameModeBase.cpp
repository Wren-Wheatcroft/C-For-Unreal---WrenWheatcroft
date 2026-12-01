// Fill out your copyright notice in the Description page of Project Settings.


#include "TankedGameModeBase.h"

void ATankedGameModeBase::OnRuleCompleted_Implementation(int32 ruleID, bool successful)
{
}

void ATankedGameModeBase::EndGame_Implementation()
{
}

void ATankedGameModeBase::RegisterGameRules_Implementation()
{
}

bool ATankedGameModeBase::CheckRules_Implementation(int32 ruleID, bool successful)
{
	return false;
}

void ATankedGameModeBase::CreateUIElementsForRules_Implementation()
{
}

void ATankedGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	RegisterGameRules();
	if (ActiveRules.IsEmpty())
		return;
	
	for (int i = 0; i < ActiveRules.Num(); i++)
	{
		ActiveRules[i]->InitRule(i);
		ActiveRules[i]->OnRuleComplete.AddUniqueDynamic(this,
		&ATankedGameModeBase::OnRuleCompleted);
	}
	CreateUIElementsForRules();
}

