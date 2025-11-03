// Copyright Epic Games, Inc. All Rights Reserved.

#include "TP_MurderGameMode.h"

#include "Core/TP_Murder_PlayerState.h"

ATP_MurderGameMode::ATP_MurderGameMode()
{
	PlayerStateClass = ATP_Murder_PlayerState::StaticClass();
}
