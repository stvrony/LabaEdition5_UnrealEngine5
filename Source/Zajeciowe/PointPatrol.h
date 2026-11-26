// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PointPatrol.generated.h"

UENUM(BlueprintType)
enum class EPatrolMode : uint8
{
	Cycle UMETA(DisplayName = "Cycle"),
	Bounce UMETA(DisplayName = "Ping-Pong")
};


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ZAJECIOWE_API UPointPatrol : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UPointPatrol();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Patrol Mode")
	TArray<TObjectPtr<AActor>> PatrolPoints;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category ="Patrol Mode")
	EPatrolMode PatrolMode = EPatrolMode::Cycle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Patrol Mode")
	float WaitTime = 2.0f;

	UFUNCTION(BlueprintCallable, Category = "Patrol Mode")
	bool GetCurrentPatrolPoint(FVector& OutLocation) const;

	UFUNCTION(BlueprintCallable, Category = "Patrol Mode")
	void GoToNextPoint();

	UFUNCTION(BlueprintCallable, Category = "Patrol Mode")
	void SetClosestPointAsCurrent(const FVector& FromLocation);


private:

	int CurrentIndex = 0;
	int Direction = 1;


protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
