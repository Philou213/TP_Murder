// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/TP_Murder_GameState.h"

#include "TP_MurderPlayerController.h"
#include "Core/SessionSubsystem.h"
#include "Net/UnrealNetwork.h"

void ATP_Murder_GameState::OnRep_GameEnded()
{
	if (ATP_MurderPlayerController* PC = Cast<ATP_MurderPlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		PC->Client_OnGameEnded(GameEnded);
	}
}

void ATP_Murder_GameState::SetNbInnnocentsAlive(int newNumber)
{
	if (!HasAuthority()) return;

	NbInnocentsAlive = newNumber;
	if (NbInnocentsAlive <= 0)
	{
		GameEnded = 2;
		OnRep_GameEnded();
		GetWorld()->GetTimerManager().SetTimer(GameEndTimer, this, &ATP_Murder_GameState::OnGameEndTimerFinished,5, false);
	}
}

void ATP_Murder_GameState::OnRep_TasksDone() const
{
	OnTasksUpdated.Broadcast(NbTasksDone, NbTasksRequired);
}

void ATP_Murder_GameState::OnRep_TasksRequired() const
{
	OnTasksUpdated.Broadcast(NbTasksDone, NbTasksRequired);
}

void ATP_Murder_GameState::AddTaskDone(const int Amount)
{
	if (HasAuthority())
	{
		NbTasksDone += Amount;
		if (NbTasksDone < 0) NbTasksDone = 0;

		OnTasksUpdated.Broadcast(NbTasksDone, NbTasksRequired);

		if (NbTasksDone >= NbTasksRequired)
		{
			GameEnded = 1;
			OnRep_GameEnded();
			GetWorld()->GetTimerManager().SetTimer(GameEndTimer, this, &ATP_Murder_GameState::OnGameEndTimerFinished,5, false);
		}
	}
	
}

void ATP_Murder_GameState::SetTaskRequired(const int Amount)
{
	if (HasAuthority())
	{
		NbTasksRequired = Amount;

		OnTasksUpdated.Broadcast(NbTasksDone, NbTasksRequired);
	}
}

float ATP_Murder_GameState::GetRemainingTime(float ClientServerDelta) const
{
	if (MatchEndTime <= 0.f)
		return 0.f;

	// Local world time + correction (to estimate real server time)
	const float ServerTimeEstimate = GetWorld()->GetRealTimeSeconds() + ClientServerDelta;
	
	const float Remaining = MatchEndTime - ServerTimeEstimate;

	return FMath::Max(0.f, Remaining);
}

void ATP_Murder_GameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ATP_Murder_GameState, NbTasksDone);
	DOREPLIFETIME(ATP_Murder_GameState, NbTasksRequired);
	DOREPLIFETIME(ATP_Murder_GameState, MatchEndTime);
	DOREPLIFETIME(ATP_Murder_GameState, NbInnocentsAlive);
	DOREPLIFETIME(ATP_Murder_GameState, GameEnded);
}

void ATP_Murder_GameState::OnGameEndTimerFinished()
{
	if (USessionSubsystem* SessionManager = GetGameInstance()->GetSubsystem<USessionSubsystem>())
	{
		SessionManager->GoBackToLobby();
	}
}
