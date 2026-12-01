// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BaseGameRule.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRuleCompleteSignature, int32, RuleID, bool, Successful);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRuleUpdatedSignature);
UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UBaseGameRule : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UBaseGameRule();
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	int32 RuleID = 0;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool Completed = false;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool MajorRule = false;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TSubclassOf<class UUserWidget> RuleUI;
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void InitRule(int32 InRuleID);
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void UpdateRuleConditions();
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void CompleteRule();
	UPROPERTY(BlueprintCallable, BlueprintAssignable);
	FRuleCompleteSignature OnRuleComplete;
	UPROPERTY(BlueprintCallable, BlueprintAssignable)
	FRuleUpdatedSignature OnRuleUpdated;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
