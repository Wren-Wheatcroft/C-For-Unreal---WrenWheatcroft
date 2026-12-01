// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BaseGameRule.h"
#include "TankedGameModeBase.generated.h"


/**
 * 
 */
UCLASS(Abstract)
class BLASTER_API ATankedGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<TObjectPtr<UBaseGameRule>> ActiveRules;
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OnRuleCompleted(int32 ruleID, bool successful);
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void EndGame();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void RegisterGameRules();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool CheckRules(int32 ruleID, bool successful);
	UFUNCTION(BlueprintNativeEvent)
	void CreateUIElementsForRules();
	virtual void BeginPlay() override;
	
};

