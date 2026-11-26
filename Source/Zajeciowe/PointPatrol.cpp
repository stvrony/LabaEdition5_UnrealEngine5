// Fill out your copyright notice in the Description page of Project Settings.

#include "BTDecorator_HasLineOfSight.h"
#include "PointPatrol.h"

// Sets default values for this component's properties
UPointPatrol::UPointPatrol()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

bool UPointPatrol::GetCurrentPatrolPoint(FVector& OutLocation) const
{
	if (!PatrolPoints.IsValidIndex(CurrentIndex) || !IsValid(PatrolPoints[CurrentIndex]))
	{
		return false;
	}

	OutLocation = PatrolPoints[CurrentIndex]->GetActorLocation();
	return true;
}

void UPointPatrol::GoToNextPoint()
{
	const int Num = PatrolPoints.Num();
	if (Num <= 1)
	{
		CurrentIndex = 0;
		return;
	}

	if (PatrolMode == EPatrolMode::Cycle)
	{
		CurrentIndex = (CurrentIndex + 1) % Num;
	}

	else
	{
		int Next = CurrentIndex + Direction;
		if (!PatrolPoints.IsValidIndex(Next))
		{
			Direction *= -1;
			Next = CurrentIndex + Direction;
		}

	CurrentIndex = Next;
	}
}

void UPointPatrol::SetClosestPointAsCurrent(const FVector& FromLocation)
{
	float BestDist = TNumericLimits<float>::Max();
	int BestIndex = INDEX_NONE;

	for (int i = 0; i < PatrolPoints.Num(); ++i)
	{
		if (!IsValid(PatrolPoints[i]))
		{
			continue;
		}

		const float DistSq = FVector::DistSquared(FromLocation, PatrolPoints[i]->GetActorLocation());
		if (DistSq < BestDist)
		{
			BestDist = DistSq;
			BestIndex = i;
		}
	}

	if (BestIndex != INDEX_NONE)
	{
		CurrentIndex = BestIndex;
	}
}


 //Called when the game starts
void UPointPatrol::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


 //Called every frame
void UPointPatrol::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

