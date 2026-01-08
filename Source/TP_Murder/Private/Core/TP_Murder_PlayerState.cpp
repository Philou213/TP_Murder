// Fill out your copyright notice in the Description page of Project Settings.



#include "Public/Core/TP_Murder_PlayerState.h"
#include "Net/UnrealNetwork.h"

void ATP_Murder_PlayerState::OnRep_PlayerRole()
{
	OnRoleUpdated.Broadcast(PlayerRole);
}

void ATP_Murder_PlayerState::OnRep_PlayerColor()
{
	OnColorUpdated.Broadcast(PlayerColor);
}

void ATP_Murder_PlayerState::SetPlayerRole(EPlayerRole NewRole)
{
	if (HasAuthority())
	{
		PlayerRole = NewRole;
		OnRoleUpdated.Broadcast(PlayerRole);
		ForceNetUpdate();
	}
}

void ATP_Murder_PlayerState::SetPlayerColor(FColor NewColor)
{
	if (HasAuthority())
	{
		PlayerColor = NewColor;
		OnColorUpdated.Broadcast(PlayerColor);
		ForceNetUpdate();
	}
}


void ATP_Murder_PlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(ATP_Murder_PlayerState, PlayerRole, COND_OwnerOnly);
	DOREPLIFETIME(ATP_Murder_PlayerState, PlayerColor);
}


EPlayerRole ATP_Murder_PlayerState::GetVisibleRoleFor(const ATP_Murder_PlayerState* Target)
{
	if (!Target) return EPlayerRole::Unknown;
	if (Target == this) return PlayerRole; // owner knows own role
	const EPlayerRole* Found = VisibleRolesMap.Find(const_cast<ATP_Murder_PlayerState*>(Target));
	return Found ? *Found : EPlayerRole::Unknown;
}

void ATP_Murder_PlayerState::CopyProperties(APlayerState* PlayerState)
{
	Super::CopyProperties(PlayerState);

	if (ATP_Murder_PlayerState* NewPlayerState = Cast<ATP_Murder_PlayerState>(PlayerState))
	{
		NewPlayerState->PlayerColor = PlayerColor;
		NewPlayerState->ClockOffset = ClockOffset;
		NewPlayerState->Ping = Ping;
	}
}
