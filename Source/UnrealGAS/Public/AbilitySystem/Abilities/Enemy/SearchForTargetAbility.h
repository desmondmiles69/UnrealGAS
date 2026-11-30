// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GameplayAbilityBase.h"
#include "SearchForTargetAbility.generated.h"

namespace EPathFollowingResult
{
	enum Type : int;
}

class UAITask_MoveTo;
class ABaseCharacter;
class UAbilityTask_WaitDelay;
class UCustomWaitGameplayEvent;
class AAIController;
class AEnemyCharacter;
/**
 * 
 */
UCLASS()
class UNREALGAS_API USearchForTargetAbility : public UGameplayAbilityBase
{
	GENERATED_BODY()
public:
	USearchForTargetAbility();
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	TWeakObjectPtr<AEnemyCharacter> OwningEnemy;
	TWeakObjectPtr<AAIController> OwningAiController;
	TWeakObjectPtr<ABaseCharacter> TargetBaseCharacter;

private:
	UPROPERTY()
	TObjectPtr<UCustomWaitGameplayEvent> WaitGameplayEvent;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> SearchDelayTask;

	UPROPERTY()
	TObjectPtr<UAITask_MoveTo> MoveToLocationOrActorTask;

	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> AttackDelayTask;
	
	void StartSearch();
	void MoveToTargetAndAttack();

	UFUNCTION()
	void Search();

	UFUNCTION()
	void EndAttackEventRecieved(FGameplayEventData Payload);

	UFUNCTION()
	void AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController);

	UFUNCTION()
	void Attack();
};
