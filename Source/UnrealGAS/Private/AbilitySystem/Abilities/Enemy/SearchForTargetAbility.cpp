// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Enemy/SearchForTargetAbility.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "Abilities/Async/AbilityAsync_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "AbilitySystem/Abilities/AbilityTasks/CustomWaitGameplayEvent.h"
#include "Characters/Enemy/EnemyCharacter.h"
#include "GameplayTags/Tags.h"
#include "Tasks/AITask_MoveTo.h"
#include "Utils/CustomBlueprintFunctionLibrary.h"

USearchForTargetAbility::USearchForTargetAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void USearchForTargetAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	OwningEnemy = Cast<AEnemyCharacter>(GetAvatarActorFromActorInfo());
	check(OwningEnemy.IsValid())
	
	OwningAiController = Cast<AAIController>(OwningEnemy->GetController());
	check(OwningAiController.IsValid())

	StartSearch();
	
	WaitGameplayEvent = UCustomWaitGameplayEvent::WaitGameplayEventToActorProxy(GetAvatarActorFromActorInfo(), Tags::Events::Enemy::EndAttack);
	WaitGameplayEvent->EventReceived.AddDynamic(this, &ThisClass::EndAttackEventRecieved);
	WaitGameplayEvent->StartActivation();
}

void USearchForTargetAbility::EndAttackEventRecieved(FGameplayEventData Payload)
{
	StartSearch();
}

void USearchForTargetAbility::StartSearch()
{
	if(GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, TEXT("USearchForTargetAbility::StartSearch"));
	}
	if(!OwningEnemy.IsValid())
	{
		return;
	}

	float delayTime = FMath::RandRange(OwningEnemy->MinAttackDelay, OwningEnemy->MaxAttackDelay);
	SearchDelayTask = UAbilityTask_WaitDelay::WaitDelay(this, delayTime);
	SearchDelayTask->OnFinish.AddDynamic(this, &ThisClass::Search);
	SearchDelayTask->Activate();
}

void USearchForTargetAbility::MoveToTargetAndAttack()
{
	if(!OwningEnemy.IsValid() || !OwningAiController.IsValid() || !TargetBaseCharacter.IsValid())
	{
		return;
	}

	if(!OwningEnemy->GetIsAlive())
	{
		StartSearch();
		return;
	}

	MoveToLocationOrActorTask = UAITask_MoveTo::AIMoveTo(OwningAiController.Get(), FVector(), TargetBaseCharacter.Get(), OwningEnemy->AcceptanceRadius);
	MoveToLocationOrActorTask->OnMoveTaskFinished.AddUObject(this, &ThisClass::AttackTarget);
	MoveToLocationOrActorTask->ConditionalPerformMove();
}

void USearchForTargetAbility::AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController)
{
	if(Result != EPathFollowingResult::Success)
	{
		StartSearch();
		return;
	}
	
	if(!OwningEnemy.IsValid())
	{
		return;
	}
	OwningEnemy->RotateToTarget(TargetBaseCharacter.Get());
	
	AttackDelayTask = UAbilityTask_WaitDelay::WaitDelay(this, OwningEnemy->GetTimelineLength());
	AttackDelayTask->OnFinish.AddDynamic(this, &ThisClass::Attack);
	AttackDelayTask->Activate();
}

void USearchForTargetAbility::Attack()
{
	FGameplayTag attackTag = Tags::AbilityTags::Enemy::Attack;
	GetAbilitySystemComponentFromActorInfo()->TryActivateAbilitiesByTag(attackTag.GetSingleTagContainer());
}

void USearchForTargetAbility::Search()
{
	FVector searchOrigin = GetAvatarActorFromActorInfo()->GetActorLocation();
	FClosestActorWithTagResult closestActorWithTagResult = UCustomBlueprintFunctionLibrary::FindClosestActorWithTag(this, searchOrigin, PlayerTags::Player);
	TargetBaseCharacter = Cast<ABaseCharacter>(closestActorWithTagResult.Actor);

	if(!TargetBaseCharacter.IsValid())
	{
		StartSearch();
		return;
	}

	if(TargetBaseCharacter->GetIsAlive())
	{
		MoveToTargetAndAttack();
	}
	else
	{
		StartSearch();
	}
}