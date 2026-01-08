// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TP_MurderGameMode.h"
#include "TP_Murder_Gamemode.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API ATP_Murder_Gamemode : public ATP_MurderGameMode
{
	GENERATED_BODY()

public:
	ATP_Murder_Gamemode();
	virtual void Tick(float DeltaTime) override;
	virtual void HandleSeamlessTravelPlayer(AController*& C) override;
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	void StartMatchCountdown(float Duration);
	void OnMatchEndTimer();
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere ,Category="Rules")
	int RatioEnemy = 1;

	UPROPERTY(EditAnywhere ,Category="Rules")
	int NbOfTasksRequired = 3;

	UPROPERTY(EditAnywhere ,Category="Rules")
	float MatchDuration = 120;
	
private:
	TArray<APlayerController*> ConnectedPlayers;
	FTimerHandle EndMatchHandle;
	bool bRolesAssigned = false;
	int ArrivedPlayerCount = 0;
	int ExpectedPlayerCount = 0;
	void AssignRoles() const;
	void AssignTasksRequired() const;
	void SendMaskedRolesToAllClients() const;
};
