// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SessionSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API USessionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	void HandleNetworkFailure(UWorld* World, UNetDriver* NetDriver, ENetworkFailure::Type Arg, const FString& String);
	void HandleTravelFailure(UWorld* World, ETravelFailure::Type Arg, const FString& String);
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	void HostGame();
	void JoinGame(const FString& IPAddress);
	void StartGame();
	void GoBackToLobby();
	void GoToMainMenu();
};
