// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TP_MurderGameMode.h"
#include "GameFramework/GameMode.h"
#include "Lobby_GameMode.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API ALobby_GameMode : public ATP_MurderGameMode
{
	GENERATED_BODY()

public:
	ALobby_GameMode();

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Lobby")
	float LobbyEndTime = 5;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Lobby")
	int NbPlayersRequired = 2;
	
	virtual void PostLogin(APlayerController* NewPlayer) override;
	virtual void HandleSeamlessTravelPlayer(AController*& C) override;
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;


private:
	FTimerHandle EndLobbyHandle;
	void StartMatchCountdown(float Duration);
	void OnLobbyEndTimer();
};
