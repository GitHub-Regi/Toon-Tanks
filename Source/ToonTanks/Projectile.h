// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Projectile.generated.h"

class UProjectileMovementComponent;
class UParticleSystem;
class UParticleSystemComponent;
class USoundBase;
class UCameraShakeBase;

UCLASS()
class TOONTANKS_API AProjectile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AProjectile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly, Category="Components")
	UStaticMeshComponent* ProjectileMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta=(AllowPrivateAccess=true))
	UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditAnywhere, Category="Projectile")
	float InitialSpeed = 5.0f;
	UPROPERTY(EditAnywhere, Category="Projectile")
	float MaxSpeed = 50.0f;
	UPROPERTY(EditAnywhere, Category="Projectile")
	float DamageAmount = 50.0f;
	
	UPROPERTY(EditAnywhere, Category="Projectile")
	UParticleSystem* HitParticles;
	
	UPROPERTY(VisibleAnywhere, Category="Projectile")
    UParticleSystemComponent* TrailParticles;

	UPROPERTY(EditAnywhere, Category="Projectile")
	USoundBase* LaunchSound;
	UPROPERTY(EditAnywhere, Category="Projectile")
	USoundBase* HitSound;

	UPROPERTY(EditAnywhere, Category="Combat")
	TSubclassOf<UCameraShakeBase> HitCameraShakeClass;


	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
