// Fill out your copyright notice in the Description page of Project Settings.
#include "Core/Lobby_GameState.h"
#include "Net/UnrealNetwork.h"

float ALobby_GameState::GetRemainingTime(float ClientServerDelta) const
{
	if (LobbyEndTime <= 0.f)
		return 0.f;

	// Local world time + correction (to estimate real server time)
	const float ServerTimeEstimate = GetWorld()->GetRealTimeSeconds() + ClientServerDelta;
	
	const float Remaining = LobbyEndTime - ServerTimeEstimate;

	return FMath::Max(0.f, Remaining);
}

void ALobby_GameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ALobby_GameState, LobbyEndTime);
}
