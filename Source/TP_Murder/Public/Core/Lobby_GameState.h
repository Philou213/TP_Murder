// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "Lobby_GameState.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API ALobby_GameState : public AGameState
{
	GENERATED_BODY()

public:
	UPROPERTY(Replicated)
	float LobbyEndTime = 0.f;

	UFUNCTION(BlueprintCallable)
	float GetRemainingTime(float ClientServerDelta = 0.f) const;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
};
