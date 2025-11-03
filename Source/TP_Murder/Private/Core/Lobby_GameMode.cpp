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

	if (NumPlayers >= NbPlayersRequired)
	{
		StartMatchCountdown(LobbyEndTime);
	}
}

void ALobby_GameMode::HandleSeamlessTravelPlayer(AController*& C)
{
	Super::HandleSeamlessTravelPlayer(C);

	if (AGameStateBase* GS = GameState)
	{
		 if (GS->PlayerArray.Num() >= NbPlayersRequired) StartMatchCountdown(LobbyEndTime);
	}
}

void ALobby_GameMode::BeginPlay()
{
	Super::BeginPlay();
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

void ALobby_GameMode::StartMatchCountdown(float Duration)
{
	if (ALobby_GameState* GS = GetGameState<ALobby_GameState>())
	{
		GS->LobbyEndTime = GetWorld()->GetRealTimeSeconds() + Duration;
	}

	//GetWorldTimerManager().SetTimer(EndLobbyHandle, this, &ALobby_GameMode::OnLobbyEndTimer, Duration, false);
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
