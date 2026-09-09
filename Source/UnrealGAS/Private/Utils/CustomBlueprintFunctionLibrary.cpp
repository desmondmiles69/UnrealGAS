// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/CustomBlueprintFunctionLibrary.h"

#include "Characters/BaseCharacter.h"
#include "Kismet/GameplayStatics.h"

EHitDirection UCustomBlueprintFunctionLibrary::GetHitDirection(const FVector& forward, const FVector& toInstigator)
{
	const float dot = FVector::DotProduct(forward, toInstigator);

	if (dot < -0.5)
	{
		return EHitDirection::Back;
	}

	if (dot < 0.5)
	{
		const FVector cross = FVector::CrossProduct(forward, toInstigator);
		if (cross.Z < 0.0f)
		{
			return EHitDirection::Left;
		}
		return EHitDirection::Right;
	}

	return EHitDirection::Forward;
}

FName UCustomBlueprintFunctionLibrary::GetHitDirectionName(const EHitDirection& hitDirection)
{
	switch(hitDirection)
	{
		case EHitDirection::Back: return FName("Back");
		case EHitDirection::Forward: return FName("Forward");
		case EHitDirection::Right: return FName("Right");
		case EHitDirection::Left: return FName("Left");
		default: return FName("None");
	}
}

FClosestActorWithTagResult UCustomBlueprintFunctionLibrary::FindClosestActorWithTag(const UObject* WorldContextObject, const FVector& Origin, const FName& Tag)
{
	TArray<AActor*> ActorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(WorldContextObject, Tag, ActorsWithTag);

	float ClosestDistance = TNumericLimits<float>::Max();
	AActor* ClosestActor = nullptr;

	for(AActor* actor : ActorsWithTag)
	{
		if(!IsValid(actor))
		{
			continue;
		}

		ABaseCharacter* BaseCharacter = Cast<ABaseCharacter>(actor);
		if(!IsValid(BaseCharacter) || !BaseCharacter->GetIsAlive())
		{
			continue;
		}

		const float distance = FVector::Dist(Origin, actor->GetActorLocation());
		if(distance < ClosestDistance)
		{
			ClosestDistance = distance;
			ClosestActor = actor;
		}
	}
	
	FClosestActorWithTagResult result;
	result.Actor = ClosestActor;
	result.Distance = ClosestDistance;
	 
	return result;
}
