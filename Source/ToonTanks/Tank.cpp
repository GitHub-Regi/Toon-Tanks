// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "DrawDebughelpers.h"

ATank::ATank()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(RootComponent);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
}

void ATank::BeginPlay()
{
	Super::BeginPlay();
	
	if ((TankPlayerController = Cast<APlayerController>(GetController())))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(TankPlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(TankMappingContext, 0);
		}
	}
}

void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		FHitResult HitResult;
		
		PlayerController->GetHitResultUnderCursor(ECC_Visibility, false, HitResult);

		//DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 20.0f, 12, FColor::Red, false, -1.0f);
		RotateTurret(HitResult.ImpactPoint);
	}
}

void ATank::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATank::Move);
		EnhancedInputComponent->BindAction(TurnAction, ETriggerEvent::Triggered, this, &ATank::Turn);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Triggered, this, &ATank::CheckFireCondition);
	}
}

void ATank::Move(const FInputActionValue& Value)
{
	FVector DeltaLocation = FVector::ZeroVector;
	const float DeltaTime = UGameplayStatics::GetWorldDeltaSeconds(this);
	
	const float InputValue = Value.Get<float>();
	if (InputValue < 0)
	{
		IsGoingForward = false;
	}
	else
	{
		IsGoingForward = true;
	}
	DeltaLocation.X = InputValue * Speed * DeltaTime;

	AddActorLocalOffset(DeltaLocation, true);
}

void ATank::Turn(const FInputActionValue& Value)
{
	FRotator DeltaRotation = FRotator::ZeroRotator;
	const float DeltaTime = UGameplayStatics::GetWorldDeltaSeconds(this);

	float InputValue = Value.Get<float>();
	if (IsGoingForward == false)
	{
		InputValue = -InputValue;
	}
	DeltaRotation.Yaw = InputValue * RotationSpeed * DeltaTime;

	AddActorLocalRotation(DeltaRotation, true);
}

void ATank::CheckFireCondition(const FInputActionValue& Value)
{
	const bool InputValue = Value.Get<bool>();
	if (InputValue == true && bCanFire)
	{
		Fire();
		bCanFire = false;
		GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ATank::SetCanFire, FireRate, false);
	}
}

void ATank::SetCanFire()
{
	bCanFire = true;
}


void ATank::HandleDestruction()
{
	Super::HandleDestruction();

	SetActorHiddenInGame(true);
	SetActorTickEnabled(false);
	bIsAlive = false;
}

