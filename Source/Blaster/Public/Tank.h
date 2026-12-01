// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Inputable.h"
#include "Tank.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FHealthUpdatedSignature, float, HealthRatio);
UCLASS(Abstract)
class BLASTER_API ATank : public ACharacter, public IInputable{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ATank();
	virtual void IMove_Implementation(float inputValue) override;
	virtual void ITurn_Implementation(float inputValue) override;
	virtual void IPrimaryAction_Implementation(bool bPressed) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UArrowComponent> RotTracks;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UStaticMeshComponent> Plane;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UStaticMeshComponent> Track01;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UStaticMeshComponent> Track02;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class USpringArmComponent> SpringArm;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UCameraComponent> Camera;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UStaticMeshComponent> TCore01;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UStaticMeshComponent> TGun01;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UStaticMeshComponent> TGun02;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UArrowComponent> W1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UArrowComponent> W2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UArrowComponent> W3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UArrowComponent> W4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UCascadeParticleSystemComponent> Treads;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UCascadeParticleSystemComponent> Treads1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<class UHealthComponent> Health1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> TankShot;

	bool bCanFire = true;
	int32 CurrentBarrel = 0;
	FTimerHandle FireTimer;
	void ResetFire();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	UPROPERTY(BlueprintAssignable)
	FHealthUpdatedSignature OnHealthUpdated;
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void HealthChangedHandler(bool bPositive, float newHealth,float healthDelta, float healthRatio);

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
