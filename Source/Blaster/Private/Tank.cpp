// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"
#include "Components/ArrowComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "CascadeParticleSystemComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "TimerManager.h"
#include "HealthComponent.h"


// Sets default values
ATank::ATank()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	RotTracks = CreateDefaultSubobject<UArrowComponent>(TEXT("RotTracks"));
	RotTracks->SetupAttachment(RootComponent);
	Plane = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Plane"));
	Plane->SetupAttachment(RotTracks);
	Track01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Track01"));
	Track01->SetupAttachment(RotTracks);
	Track02 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Track02"));
	Track02->SetupAttachment(RotTracks);
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->SetRelativeRotation(FRotator(-70.0f, 0.0f, 0.0f));
	SpringArm->TargetArmLength = 500.0f;
	SpringArm->bDoCollisionTest = false;
	SpringArm->bEnableCameraLag = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	
	TCore01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TCore01"));
	TCore01->SetupAttachment(RootComponent);
	TGun01 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TGun01"));
	TGun01->SetupAttachment(TCore01);
	TGun02 = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TGun02"));
	TGun02->SetupAttachment(TCore01);
	
	W1 = CreateDefaultSubobject<UArrowComponent>(TEXT("W1"));
	W1->SetupAttachment(TGun01);
	W2 = CreateDefaultSubobject<UArrowComponent>(TEXT("W2"));
	W2->SetupAttachment(TGun01);
	W3 = CreateDefaultSubobject<UArrowComponent>(TEXT("W3"));
	W3->SetupAttachment(TGun02);
	W4 = CreateDefaultSubobject<UArrowComponent>(TEXT("W4"));
	W4->SetupAttachment(TGun02);
	
	Treads = CreateDefaultSubobject<UCascadeParticleSystemComponent>(TEXT("Treads"));
	Treads->SetupAttachment(RotTracks);
	Treads1 = CreateDefaultSubobject<UCascadeParticleSystemComponent>(TEXT("Treads1"));
	Treads1->SetupAttachment(RotTracks);
	
	Health1 = CreateDefaultSubobject<UHealthComponent>(TEXT("Health1"));
}

// Called when the game starts or when spawned
void ATank::BeginPlay()
{
	Super::BeginPlay();
	Health1->OnHealthModified.AddUniqueDynamic(this, &ATank::HealthChangedHandler);

	Health1->ResetHealth();
	
}

// Called every frame
void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ETraceTypeQuery TraceType =
		UEngineTypes::ConvertToTraceType(ECollisionChannel::ECC_Visibility);

	FHitResult HitResult;

	GetLocalViewingPlayerController()->GetHitResultUnderCursorByChannel(
		TraceType, true, HitResult);

	FVector newVector = FVector(
		HitResult.Location.X,
		HitResult.Location.Y,
		TCore01->GetComponentLocation().Z);

	FRotator newRotation = UKismetMathLibrary::FindLookAtRotation(
		TCore01->GetComponentLocation(), newVector);

	TCore01->SetWorldRotation(newRotation);
}

// Called to bind functionality to input
void ATank::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
void ATank::IMove_Implementation(float inputValue)
{
	AddMovementInput(RotTracks->GetForwardVector(), inputValue * 0.5f);

}

void ATank::ITurn_Implementation(float inputValue)
{
    RotTracks->AddRelativeRotation(FRotator(0.0f, inputValue, 0.0f));
}

void ATank::IPrimaryAction_Implementation(bool bPressed)
{
	if (!bPressed || !TankShot || !bCanFire)
		return;

		FActorSpawnParameters SpawnParameters;
		SpawnParameters.SpawnCollisionHandlingOverride =
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		SpawnParameters.Instigator = this;

	UArrowComponent* FirePoints[] = {W1, W2, W3, W4};

	FVector SpawnLocation = FirePoints[CurrentBarrel]->GetComponentLocation();
	FRotator SpawnRotation = FirePoints[CurrentBarrel]->GetComponentRotation();

	CurrentBarrel = (CurrentBarrel + 1) % 4;
		GetWorld()->SpawnActor(TankShot, &SpawnLocation,
			&SpawnRotation, SpawnParameters);
	
	bCanFire = false;

	GetWorldTimerManager().SetTimer(
		FireTimer, this, &ATank::ResetFire, 0.2f, false);
}
void ATank::ResetFire()
{
	bCanFire = true;
}
void ATank::HealthChangedHandler_Implementation(
	bool bPositive, float newHealth,
	float healthDelta, float healthRatio)
{
	OnHealthUpdated.Broadcast(healthRatio);
}

