// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/RewindSubsystem.h"

bool URewindSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	if (const UWorld* World = Outer->GetWorld())
	{
		// Only create on server
		return World->GetNetMode() != NM_Client;
	}
	return false;
}

void URewindSubsystem::AddRewindableActor(AActor* Actor, URewindableComponent* Component)
{
	RewindableActors.Add(FRewindableActor(Actor, Component));
}

void URewindSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	FRewindSnapshot RewindSnapshot = FRewindSnapshot();
	RewindSnapshot.ServerTime = GetWorld()->GetRealTimeSeconds();

	for (const FRewindableActor& RewindableActor : RewindableActors)
	{
		if (RewindableActor.Component == nullptr) continue;
		const FVector Position = RewindableActor.Component->GetComponentLocation();

		FRewindActorData ActorData = FRewindActorData(RewindableActor.Actor, Position);
		RewindSnapshot.ActorsData.Add(ActorData);

		/*DrawDebugCapsule(
			GetWorld(),
			Position,
			32,
			64,
			FQuat::Identity,
			FColor::Yellow,
			false,
			1.0f             // durée
		);*/
	}

	History.Add(RewindSnapshot);
	RemoveOldSnapshots(RewindSnapshot.ServerTime);
}

TStatId URewindSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UYourSubsystem, STATGROUP_Tickables);
}

void URewindSubsystem::RemoveOldSnapshots(const float CurrentTime)
{
	const float MaxTime = CurrentTime - 1.0f;

	History.RemoveAll([&](const FRewindSnapshot& Snap)
	{
		return Snap.ServerTime < MaxTime;
	});
}

bool URewindSubsystem::IsShotConfirmed(float EstimatedServerTime, FVector TraceStartPosition, FVector TraceRotation,
	AActor* Shooter, AActor* PlayerShot, float TraceMaxRange)
{
	if (FRewindSnapshot* InterpolatedSnapshot = GetInterpolatedSnapshot(EstimatedServerTime))
	{
		MoveAllRewindableActors(InterpolatedSnapshot);
		const bool IsShotConfirmed = IsShotConfirmedInServer(TraceStartPosition, TraceRotation, Shooter, PlayerShot, TraceMaxRange);
		ResetAllRewindableActors();
		return IsShotConfirmed;
	}
	return false;
}


FRewindSnapshot* URewindSubsystem::GetInterpolatedSnapshot(float TargetTime)
{
	//Interpolated snapshot
	FRewindSnapshot* InterpolatedSnapshot = new FRewindSnapshot();
	InterpolatedSnapshot->ServerTime = TargetTime;

	//Previous and next snapshots
	const FRewindSnapshot* Prev = nullptr;
	const FRewindSnapshot* Next = nullptr;

	if (!GetSnapshotsAroundTime(TargetTime, Prev, Next)) return nullptr;

	// Direct snapshot found
	if (!Next || Prev->ServerTime == TargetTime)
	{
		InterpolatedSnapshot->ActorsData = Prev->ActorsData;
		return InterpolatedSnapshot;
	}

	const float T1 = Prev->ServerTime;
	const float T2 = Next->ServerTime;
	const float Alpha = (TargetTime - T1) / (T2 - T1);

	// Interpolate between Previous and Next snapshots
	for (const FRewindActorData& PrevData : Prev->ActorsData)
	{
		AActor* Actor = PrevData.Actor.Get();
		if (!Actor)
			continue;

		const FRewindActorData* NextData = nullptr;

		// Find same actor in next snapshot
		for (const FRewindActorData& D : Next->ActorsData)
		{
			if (D.Actor.Get() == Actor)
			{
				NextData = &D;
				break;
			}
		}

		FVector FinalPos;

		if (NextData)
		{
			// Linear interpolation between frame A and B
			FinalPos = FMath::Lerp(
				PrevData.ComponentPosition,
				NextData->ComponentPosition,
				Alpha
			);
		}
		else
		{
			// Actor missing → fallback
			FinalPos = PrevData.ComponentPosition;
		}
		
		// Add the interpolated ActorData
		InterpolatedSnapshot->ActorsData.Add(FRewindActorData(Actor, FinalPos));
	}
	return InterpolatedSnapshot;
}

bool URewindSubsystem::GetSnapshotsAroundTime(float TargetTime, const FRewindSnapshot*& PreviousSnapshot,
	const FRewindSnapshot*& NextSnapshot)
{
	PreviousSnapshot = nullptr;
	NextSnapshot = nullptr;

	const int32 Count = History.Num();
	if (Count == 0) // No snapshots recorded
		return false;

	// Before the first snapshot → no interpolation (Oldest snapshot)
	if (TargetTime <= History[0].ServerTime)
	{
		PreviousSnapshot = &History[0];
		return true;
	}

	// After the last snapshot → no interpolation (Latest snapshot)
	if (TargetTime >= History[Count - 1].ServerTime)
	{
		PreviousSnapshot = &History[Count - 1];
		return true;
	}

	// Search between two frames
	for (int32 i = 0; i < Count - 1; i++)
	{
		const FRewindSnapshot& A = History[i];
		const FRewindSnapshot& B = History[i + 1];

		// Exact match
		if (FMath::IsNearlyEqual(A.ServerTime, TargetTime))
		{
			PreviousSnapshot = &A;
			return true;
		}

		// Found interval
		if (TargetTime >= A.ServerTime && TargetTime <= B.ServerTime)
		{
			PreviousSnapshot = &A;
			NextSnapshot = &B;
			return true;
		}
	}

	return false;
}


void URewindSubsystem::MoveAllRewindableActors(FRewindSnapshot* Snapshot)
{
	// Loop through all Rewindable actors
	for (const FRewindableActor& RActor : RewindableActors)
	{
		const AActor* Actor = RActor.Actor.Get();
		URewindableComponent* RewindableComponent = RActor.Component.Get();

		if (!Actor || !RewindableComponent)
			continue;

		// Look for this actor in the snapshot
		const FRewindActorData* Found = nullptr;
		for (const FRewindActorData& SnapData : Snapshot->ActorsData)
		{
			// Get the Actor Snapshot data if it is the same actor
			if (SnapData.Actor.Get() == Actor)
			{
				Found = &SnapData;
				break;
			}
		}

		if (!Found)	continue;

		// Apply position to the component
		RewindableComponent->SetWorldLocation(Found->ComponentPosition);
	}
}

void URewindSubsystem::ResetAllRewindableActors()
{
	// Rewind to the latest snapshot
	MoveAllRewindableActors(&History[History.Num() - 1]);
}

bool URewindSubsystem::IsShotConfirmedInServer(FVector TraceStartPosition, FVector TraceRotation, AActor* Shooter, AActor* PlayerShot, float TraceMaxRange)
{
	FVector Start = TraceStartPosition;
	FVector Forward = TraceRotation;
	FVector End = Start + Forward * TraceMaxRange;

	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(Shooter);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		Start,
		End,
		ECC_Visibility,
		CollisionParams);

	DrawDebugLine(GetWorld(), Start, End, FColor::Blue, false, 2.f, 0, 2.f);
	if (bHit && HitResult.GetActor() == PlayerShot)
	{
		
		return true; 
	}
	return false;
}
