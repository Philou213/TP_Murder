// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/Core/TP_Murder_Gamemode.h"

#include "EngineUtils.h"
#include "TP_MurderPlayerController.h"
#include "Core/SessionSubsystem.h"
#include "Core/TP_Murder_GameState.h"
#include "GameFramework/GameStateBase.h"
#include "Public/Core/TP_Murder_PlayerState.h"

ATP_Murder_Gamemode::ATP_Murder_Gamemode()
{
	bUseSeamlessTravel = true;
}

void ATP_Murder_Gamemode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (ATP_Murder_GameState* GS = GetGameState<ATP_Murder_GameState>())
	{
		if (GS->MatchEndTime != 0.f)
			if (GetWorld()->GetRealTimeSeconds() >= GS->MatchEndTime)
			{
				OnMatchEndTimer();
			}
	}
}

void ATP_Murder_Gamemode::StartMatchCountdown(float Duration)
{
	if (ATP_Murder_GameState* GS = GetGameState<ATP_Murder_GameState>())
	{
		GS->MatchEndTime = GetWorld()->GetRealTimeSeconds() + Duration;
	}

	//GetWorldTimerManager().SetTimer(EndMatchHandle, this, &ATP_Murder_Gamemode::OnMatchEndTimer, Duration, false);
}

void ATP_Murder_Gamemode::OnMatchEndTimer()
{
	if (USessionSubsystem* SessionManager = GetGameInstance()->GetSubsystem<USessionSubsystem>())
	{
		SessionManager->GoBackToLobby();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SessionManager subsystem not found!"));
	}
}

void ATP_Murder_Gamemode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

	if (CheckAllPlayersJoined())
	{
		AssignRoles();
		StartMatchCountdown(MatchDuration);
	}
}

void ATP_Murder_Gamemode::HandleSeamlessTravelPlayer(AController*& C)
{
	Super::HandleSeamlessTravelPlayer(C);

	if (CheckAllPlayersJoined())
	{
		AssignRoles();
		StartMatchCountdown(MatchDuration);
	}
}

void ATP_Murder_Gamemode::BeginPlay()
{
	Super::BeginPlay();

	AssignTasksRequired();
}

void ATP_Murder_Gamemode::AssignRoles() const
{
	//TODO: Use ratio
	// Only Server
	if (!HasAuthority()) return;

	AGameStateBase* GS = GameState;
	if (!GS) return;

	// Get all player states
	TArray<ATP_Murder_PlayerState*> PlayerStates;
	for (APlayerState* PS : GS->PlayerArray)
	{
		if (ATP_Murder_PlayerState* MyPS = Cast<ATP_Murder_PlayerState>(PS))
		{
			PlayerStates.Add(MyPS);
		}
	}

	if (PlayerStates.Num() == 0) return;

	// Shuffle array
	PlayerStates.Sort([](const ATP_Murder_PlayerState& A, const ATP_Murder_PlayerState& B)
	{
		return FMath::RandBool();
	});

	// Assign roles
	for (int32 i = 0; i < PlayerStates.Num(); ++i)
	{
		EPlayerRole PlayerRole = (i < RatioEnemy) ? EPlayerRole::Traitor : EPlayerRole::Innocent;
		PlayerStates[i]->SetPlayerRole(PlayerRole);
	}

	SendMaskedRolesToAllClients();
	
}

void ATP_Murder_Gamemode::AssignTasksRequired() const
{
	if (ATP_Murder_GameState* GS = GetGameState<ATP_Murder_GameState>())
	{
		GS->SetTaskRequired(NbOfTasksRequired);
	}
}

bool ATP_Murder_Gamemode::CheckAllPlayersJoined() const
{
	if (AGameStateBase* GS = GameState)
	{
		return GS->PlayerArray.Num() >= PlayersRequired;
	}
	return false;
}

// Build and send per-client masked roles
void ATP_Murder_Gamemode::SendMaskedRolesToAllClients() const
{
	TArray<ATP_Murder_PlayerState*> AllPS;
	for (APlayerState* PS : GameState->PlayerArray)
		if (ATP_Murder_PlayerState* MPS = Cast<ATP_Murder_PlayerState>(PS))
			AllPS.Add(MPS);

	for (APlayerController* PC : TActorRange<APlayerController>(GetWorld()))
	{
		ATP_Murder_PlayerState* ReceiverPS = Cast<ATP_Murder_PlayerState>(PC->PlayerState);
		if (!ReceiverPS) continue;

		bool bReceiverIsTraitor = (ReceiverPS->PlayerRole == EPlayerRole::Traitor);

		TArray<APlayerState*> Targets;
		TArray<uint8> VisibleRoles; // serialize as uint8

		for (ATP_Murder_PlayerState* TargetPS : AllPS)
		{
			Targets.Add(TargetPS);

			EPlayerRole RoleToSend;
			if (TargetPS->bIsDead)
				RoleToSend = EPlayerRole::Dead;			   // dead are seen by everyone
			else if (TargetPS == ReceiverPS)
				RoleToSend = TargetPS->PlayerRole;         // self sees real
			else if (bReceiverIsTraitor)
				RoleToSend = TargetPS->PlayerRole;         // traitor sees real
			else
				RoleToSend = EPlayerRole::Unknown;         // innocent sees unknown

			VisibleRoles.Add(static_cast<uint8>(RoleToSend));
		}

		ATP_MurderPlayerController* MPC = Cast<ATP_MurderPlayerController>(PC);
		if (MPC)
			MPC->Client_ReceiveVisibleRoles(Targets, VisibleRoles); // reliable RPC
	}
}


