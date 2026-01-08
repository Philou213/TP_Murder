// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "TP_Murder_GameState.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API ATP_Murder_GameState : public AGameState
{
	GENERATED_BODY()

public:
	UPROPERTY(ReplicatedUsing=OnRep_TasksDone, BlueprintReadOnly)
	int NbTasksDone = 0;

	UPROPERTY(ReplicatedUsing=OnRep_TasksRequired, BlueprintReadOnly)
	int NbTasksRequired = 0;

	UPROPERTY(Replicated)
	float MatchEndTime = 0;

	UPROPERTY(ReplicatedUsing=OnRep_GameEnded, BlueprintReadOnly)
	int GameEnded = 0;

	UFUNCTION()
	void OnRep_GameEnded();

	UFUNCTION()
	void SetNbInnnocentsAlive(int newNumber);

	UFUNCTION()
	int GetNbInnocentsAlive() { return NbInnocentsAlive; }

	UFUNCTION()
	void OnRep_TasksDone() const;
	
	UFUNCTION()
	void OnRep_TasksRequired() const;

	UFUNCTION()
	void AddTaskDone(int Amount);

	UFUNCTION()
	void SetTaskRequired(int Amount);
	float GetRemainingTime(float ClientServerDelta) const;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTasksUpdated, int32, Done, int32, Required);

	UPROPERTY(BlueprintAssignable)
	FOnTasksUpdated OnTasksUpdated;

private:
	UPROPERTY(Replicated)
	int NbInnocentsAlive = 0;

	FTimerHandle GameEndTimer;

	void OnGameEndTimerFinished();
};
