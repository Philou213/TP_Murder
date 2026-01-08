// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Component/RewindableComponent.h"
#include "Subsystems/WorldSubsystem.h"
#include "RewindSubsystem.generated.h"

USTRUCT()
struct FRewindActorData
{
	GENERATED_BODY()

	TWeakObjectPtr<AActor> Actor;
	FVector ComponentPosition;
};

USTRUCT()
struct FRewindSnapshot
{
	GENERATED_BODY()

	float ServerTime;
	TArray<FRewindActorData> ActorsData;
};

USTRUCT()
struct FRewindableActor
{
	GENERATED_BODY()
	
	TWeakObjectPtr<AActor> Actor;
	TWeakObjectPtr<URewindableComponent> Component;
};

/**
 * 
 */
UCLASS()
class TP_MURDER_API URewindSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	void AddRewindableActor(AActor* Actor, URewindableComponent* Component);
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	bool IsShotConfirmed(float EstimatedServerTime, FVector TraceStartPosition, FVector TraceRotation, AActor* Shooter, AActor* PlayerShot, float MaxRange);

private:
	TArray<FRewindSnapshot> History;
	TArray<FRewindableActor> RewindableActors;

	void RemoveOldSnapshots(float CurrentTime);
	FRewindSnapshot* GetInterpolatedSnapshot(float TargetTime);
	void MoveAllRewindableActors(FRewindSnapshot* Snapshot);
	void ResetAllRewindableActors();
	bool IsShotConfirmedInServer(FVector TraceStartPosition, FVector TraceRotation, AActor* Shooter, AActor* PlayerShot, float TraceMaxRange);
	bool GetSnapshotsAroundTime(float CurrentTime, const FRewindSnapshot*& PreviousSnapshot, const FRewindSnapshot*& NextSnapshot);
};
