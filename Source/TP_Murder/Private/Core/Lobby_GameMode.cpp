// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/Lobby_GameMode.h"

#include "Core/Lobby_GameState.h"
#include "Core/SessionSubsystem.h"

ALobby_GameMode::ALobby_GameMode()
{
	bUseSeamlessTravel = true;
}

void ALobby_GameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	RestartPlayer(NewPlayer);
}

void ALobby_GameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (ALobby_GameState* GS = GetGameState<ALobby_GameState>())
	{
		if (GS->LobbyEndTime != 0.f)
		if (GetWorld()->GetRealTimeSeconds() >= GS->LobbyEndTime)
		{
			OnLobbyEndTimer();
		}
	}
}

void ALobby_GameMode::StartMatchCountdown()
{
	{
		if (ALobby_GameState* GS = GetGameState<ALobby_GameState>())
		{
			if (GS->PlayerArray.Num() >= NbPlayersRequired && GS->LobbyEndTime == 0.f)
			{
				GS->LobbyEndTime = GetWorld()->GetRealTimeSeconds() + LobbyEndTime;
			}
		}
	}
}


void ALobby_GameMode::OnLobbyEndTimer()
{
	if (USessionSubsystem* SessionManager = GetGameInstance()->GetSubsystem<USessionSubsystem>())
	{
		SessionManager->StartGame();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SessionManager subsystem not found!"));
	}
}
