// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "EnemyCharacter.generated.h"

class UAttributeSet;
class UAbilitySystemComponent;

UCLASS()
class UNREALGAS_API AEnemyCharacter : public ABaseCharacter
{
	GENERATED_BODY()
public:
	AEnemyCharacter();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI")
	float AcceptanceRadius = 500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI")
	float MinAttackDelay = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="AI")
	float MaxAttackDelay = 0.5f;

	UFUNCTION(BlueprintImplementableEvent)
	float GetTimelineLength();
	
protected:
	virtual void BeginPlay() override;
	virtual void HandleDeath() override;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;


private:
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
};
