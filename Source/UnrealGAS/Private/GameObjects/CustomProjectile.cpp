// Fill out your copyright notice in the Description page of Project Settings.


#include "GameObjects/CustomProjectile.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectTypes.h"
#include "Characters/PlayerCharacter.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "GameplayTags/Tags.h"


// Sets default values
ACustomProjectile::ACustomProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
}

void ACustomProjectile::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);
	if (APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OtherActor))
	{
		if(!IsValid(PlayerCharacter) && !PlayerCharacter->GetIsAlive())
		{
			return;
		}
		
		UAbilitySystemComponent* asc = PlayerCharacter->GetAbilitySystemComponent();
		if(!IsValid(asc) || !HasAuthority())
		{
			return;
		}

		FGameplayEffectContextHandle effectContextHandle = asc->MakeEffectContext();
		FGameplayEffectSpecHandle specHandle = asc->MakeOutgoingSpec(DamageEffect, 1.f, effectContextHandle);

		UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(specHandle, Tags::SetByCaller::Projectile, Damage);
		
		asc->ApplyGameplayEffectSpecToSelf(*specHandle.Data.Get());

		SpawnImpactFX();
		Destroy();
	}
}



