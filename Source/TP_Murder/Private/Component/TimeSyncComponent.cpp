// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/TimeSyncComponent.h"
#include "Core/MyNetworkSubsystem.h"
#include "Core/TP_Murder_PlayerState.h"

// Sets default values for this component's properties
UTimeSyncComponent::UTimeSyncComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}



void UTimeSyncComponent::PingServer_Implementation(float ClientSendTime, int PacketID)
{
	if (APlayerController* PC = Cast<APlayerController>(GetOwner()))
	{
		const float ServerSendTime = GetWorld()->GetRealTimeSeconds();
		PingClient(ClientSendTime, ServerSendTime, PacketID);
	}
}


void UTimeSyncComponent::PingClient_Implementation(float ClientSendTime, float ServerSendTime, int PacketID)
{
	const float ClientReceiveTime = GetWorld()->GetRealTimeSeconds();
	float RTT = ClientReceiveTime - ClientSendTime;

	float ClockOffset = 0;
	// ClockOffset
	if (APlayerController* PC = Cast<APlayerController>(GetOwner()))
	{
		if (ATP_Murder_PlayerState* PS = PC->GetPlayerState<ATP_Murder_PlayerState>())
		{
			ClockOffset = ServerSendTime + PS->Ping - ClientReceiveTime;
		}
	}
	
	
	// Negative numbers means instant ping (Local)
	RTT = FMath::Max(RTT, 0.0f);
	
	if (UMyNetworkSubsystem* Sub = GetWorld()->GetSubsystem<UMyNetworkSubsystem>())
		Sub->OnPacketReceived(RTT, ClockOffset, PacketID);
}



