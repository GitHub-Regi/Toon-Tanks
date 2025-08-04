// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ToonTanksGameMode.generated.h"

class AToonTanksPlayerController;
class ATank;
/**
 * 
 */
UCLASS()
class TOONTANKS_API AToonTanksGameMode : public AGameModeBase
{
	GENERATED_BODY()

private:
	ATank* Tank;
	AToonTanksPlayerController* ToonTanksPlayerController;
	
	float StartDelay = 3.0f;

	int32 TargetTurrets = 0;
	
	
	void HandleGameStart();

	int32 GetTargetTurretCount();

protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintImplementableEvent)
	void StartGame();
	UFUNCTION(BlueprintImplementableEvent)
	void GameOver();
	UFUNCTION(BlueprintImplementableEvent)
	void Victory();

public:
	void ActorDied(AActor* DeadActor);
	
};
