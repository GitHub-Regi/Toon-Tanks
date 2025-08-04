// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "Turret.generated.h"

/**
 * 
 */
UCLASS()
class TOONTANKS_API ATurret : public ABasePawn
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	
public :
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category=Behavior)
	float FireRange = 10.0f;
	
	UPROPERTY(EditAnywhere, Category="Behavior")
	float FireRate = 2.0f;
	

	class ATank* Tank;

	FTimerHandle FireTimer;
	

	void CheckFireCondition();

	bool InFireRange();

public:
	void HandleDestruction();
	
};
