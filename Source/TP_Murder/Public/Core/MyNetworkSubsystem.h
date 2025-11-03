// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Component/TimeSyncComponent.h"
#include "Subsystems/WorldSubsystem.h"
#include "MyNetworkSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API UMyNetworkSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void TryRegisterLocalController();
	void RegisterController(APlayerController* PC);

	// Quand un packet est recu par un client
	void OnPacketReceived(float RTT, float ClockOffset, int PacketID);

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

private:
	TWeakObjectPtr<APlayerController> LocalController;
	TWeakObjectPtr<UTimeSyncComponent> LocalTimeSync;
	
	FTimerHandle PingAverageTimerHandle;
	FTimerHandle PingSendTimerHandle;
	
	TArray<float> RTTBuffer;
	int RTTBufferSize = 14;
	int CurrentIndex = 0;

	int NextPacketID = 0;

	// Calcule la latency client-serveur
	void CalculateLatency();

	// Calcul le ping selon les RTTs
	void CalculatePing();

	bool bHasRegisteredLocalController = false;
	FTimerHandle AutoRegisterHandle;
};
