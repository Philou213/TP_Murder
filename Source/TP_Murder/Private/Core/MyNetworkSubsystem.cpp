// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/MyNetworkSubsystem.h"

#include "Core/TP_Murder_PlayerState.h"

void UMyNetworkSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	if (UWorld* W = GetWorld())
	{
		W->GetTimerManager().SetTimerForNextTick(
			FTimerDelegate::CreateUObject(this, &UMyNetworkSubsystem::TryRegisterLocalController)
		);
	}
}

void UMyNetworkSubsystem::Deinitialize()
{
	Super::Deinitialize();

	if (UWorld* W = GetWorld())
	{
		W->GetTimerManager().ClearAllTimersForObject(this);
	}
	
	bHasRegisteredLocalController = false;
	LocalController.Reset();
	RTTBuffer.Empty();
}

// Pas clean, mais je n'ai pas trouvé de moyen de register le PC d'un client après un seamless travel dans le PlayerController (BeginPlay and 
//TODO :: Trouver un meilleur moyen
void UMyNetworkSubsystem::TryRegisterLocalController()
{
	if (bHasRegisteredLocalController) return;
	UWorld* W = GetWorld();
	if (!W) return;

	for (FConstPlayerControllerIterator It = W->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		if (!PC) continue;

		// Only register the controller that is local to this process
		if (PC->IsLocalController())
		{
			RegisterController(PC);
			bHasRegisteredLocalController = true;
			// stop retry timer if any
			W->GetTimerManager().ClearTimer(AutoRegisterHandle);
			return;
		}
	}
	
	W->GetTimerManager().SetTimer(AutoRegisterHandle, this, &UMyNetworkSubsystem::TryRegisterLocalController, 0.05f, false);
}

void UMyNetworkSubsystem::RegisterController(APlayerController* PC)
{
	if (PC)
	{
		//bHasRegisteredLocalController = true;
		
		// Found the local controller, store it
		LocalController = PC;
				
		// Calcule le ping moyen toutes les secondes
		GetWorld()->GetTimerManager().SetTimer(PingAverageTimerHandle, this, &UMyNetworkSubsystem::CalculatePing, 1.0f, true);

		// Envoie un ping toutes les 0.01 secondes
		GetWorld()->GetTimerManager().SetTimer(PingSendTimerHandle, this, &UMyNetworkSubsystem::CalculateLatency, 0.01f, true);
	}
}

void UMyNetworkSubsystem::CalculatePing()
{
	// Stop if the buffer is empty
	if (RTTBuffer.Num() == 0)
		return ;
	
	TArray<float> Temp = RTTBuffer;
	Temp.Sort();

	// Retirer les 2 plus hauts et 2 plus bas seulement si il y a assez de RTTs
	if (Temp.Num() > 4)
	{
		Temp.RemoveAt(0, 2);              // 2 plus bas
		Temp.RemoveAt(Temp.Num() - 2, 2); // 2 plus hauts
	}


	float Sum = 0.f;
	for (float RTT : Temp)
		Sum += RTT;
	
	float Ping = Sum / Temp.Num() / 2.f;  // ping = moyenne / 2 (One way latency)

	// Affichage debug à l’écran pendant 1 secondes en vert
	if(GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 0.99f, FColor::Green, FString::Printf(TEXT("Ping : %.1f ms"), Ping * 1000.f));
	}

	if (LocalController.IsValid())
	{
		if (ATP_Murder_PlayerState* PS = Cast<ATP_Murder_PlayerState>(LocalController->PlayerState))
		{
			PS->Ping = Ping;
		}
	}
}

void UMyNetworkSubsystem::OnPacketReceived(float RTT, float ClockOffset, int PacketID)
{
	// Override the first entry if the buffer is full
	if (RTTBuffer.Num() >= RTTBufferSize)
		RTTBuffer.RemoveAt(0);
	
	RTTBuffer.Add(RTT);
	if (LocalController.IsValid())
	{
		if (ATP_Murder_PlayerState* PS = Cast<ATP_Murder_PlayerState>(LocalController->PlayerState))
		{
			PS->ClockOffset = ClockOffset;
		}
	}
}

void UMyNetworkSubsystem::CalculateLatency()
{
	if(!LocalController.IsValid()) return;

	float ClientTime = LocalController->GetWorld()->GetRealTimeSeconds();
	int32 PacketID = NextPacketID++;

	if(UTimeSyncComponent* Component = LocalController->FindComponentByClass<UTimeSyncComponent>())
	{
		Component->PingServer(ClientTime, PacketID);
	}
}
