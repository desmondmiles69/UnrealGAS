// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CustomProjectile.generated.h"

class UProjectileMovementComponent;
class UGameplayEffect;

UCLASS()
class UNREALGAS_API ACustomProjectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACustomProjectile();
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Projectile", meta = (ExposeOnSpawn, ClampMin = "0.0"))
	float Damage = -10.f;

	UFUNCTION(BlueprintImplementableEvent, Category="Projectile")
	void SpawnImpactFX();

private:

	UPROPERTY(VisibleAnywhere, Category = "Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	UPROPERTY(EditDefaultsOnly, Category="Projectile")
	TSubclassOf<UGameplayEffect> DamageEffect;
};
