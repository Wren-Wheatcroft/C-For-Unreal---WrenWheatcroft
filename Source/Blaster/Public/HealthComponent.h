// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"


UCLASS(Blueprintable, ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class BLASTER_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UHealthComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	float GetCurrentHealth_Implementation();

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool bIsDead = false;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float CurrentHealth = 0.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float MaxHealth = 0.0f;
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool bIsInvulnerable = false;
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	float GetCurrentHealth();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void CheckDeath(AController* instigator, AActor* causer);
	
};
