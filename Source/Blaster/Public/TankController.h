// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputMappingContext.h"
#include "TankController.generated.h"

/**
 * 
 */
class UMainUiWidget;
UCLASS(Abstract)
class BLASTER_API ATankController : public APlayerController
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputMappingContext> MappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputAction> ForwardAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputAction> TurnAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Input)
	TObjectPtr<UInputAction> FireAction;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UserInterface)
	TSubclassOf<UMainUiWidget> MainUI;
	UPROPERTY(VisibleAnywhere, Category = UserInterface)
	TObjectPtr<UMainUiWidget> MainUIRef;
protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;

	void OnForward(const FInputActionInstance& Instance);
	void OnTurn(const FInputActionInstance& Instance);
	void OnFire(const FInputActionInstance& Instance);
};
