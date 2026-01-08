// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimeSyncComponent.generated.h"


UCLASS( ClassGroup=(Network), meta=(BlueprintSpawnableComponent) )
class TP_MURDER_API UTimeSyncComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTimeSyncComponent();

public:
	UFUNCTION(Server, Unreliable)
	void PingServer(float ClientSendTime, int PacketId);

	UFUNCTION(Client, Unreliable)
	void PingClient(float ClientSendTime, float ServerSendTime, int PackedId);
};
