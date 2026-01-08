// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/SessionSubsystem.h"

#include "Core/Lobby_GameMode.h"
#include "GameFramework/GameStateBase.h"
#include "Kismet/GameplayStatics.h"

void USessionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	if (GEngine)
	{
		GEngine->OnNetworkFailure().AddUObject(this, &USessionSubsystem::HandleNetworkFailure);
		GEngine->OnTravelFailure().AddUObject(this, &USessionSubsystem::HandleTravelFailure);
	}
}

void USessionSubsystem::HandleNetworkFailure(UWorld* World, UNetDriver* NetDriver, ENetworkFailure::Type FailureType,
	const FString& ErrorString)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			5.f,
			FColor::Red,
			FString::Printf(TEXT("Network failure: %s (Type %d)"), *ErrorString, static_cast<int32>(FailureType))
		);
	}
}

void USessionSubsystem::HandleTravelFailure(UWorld* World, ETravelFailure::Type FailureType, const FString& ErrorString)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1,
			5.f,
			FColor::Red,
			FString::Printf(TEXT("Travel failure: %s (Type %d)"), *ErrorString, static_cast<int32>(FailureType))
		);
	}
}



void USessionSubsystem::HostGame()
{
	const UWorld* World = GetWorld();
	if (!World) return;

	// Name of the map/level you want to host
	const FName MapName("/Game/TP_Murder/Levels/Lvl_Hub"); // Replace with your gameplay map

	const FString Options = FString(TEXT("?listen"));
	
	// Open level as a listen server
	UGameplayStatics::OpenLevel(World, MapName, true, Options);

	// Optional: log for debugging
	UE_LOG(LogTemp, Log, TEXT("Hosting game on map: %s"), *MapName.ToString());
}

void USessionSubsystem::JoinGame(const FString& IPAddress)
{
	UWorld* World = GetWorld();
	if (!World) return;

	APlayerController* PC = World->GetFirstPlayerController();
	if (!PC) return;
	
	PC->ClientTravel(IPAddress, TRAVEL_Absolute);
	
	UE_LOG(LogTemp, Log, TEXT("Joining game at: %s"), *IPAddress);
}

void USessionSubsystem::StartGame()
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (!World || World->GetAuthGameMode() == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Only the server can start the game!"));
		return;
	}

	AGameMode* GameMode = Cast<AGameMode>(World->GetAuthGameMode());
	if (GameMode)
	{
		GameMode->bUseSeamlessTravel = true;
	}

	const FName GameMap("/Game/TP_Murder/Levels/Lvl_Murder");

	int ExpectedPlayers = GetWorld()->GetGameState()->PlayerArray.Num();
	
	// Use seamless travel so PlayerControllers & PlayerStates persist
	FString Options = FString::Printf(TEXT("?listen?ExpectedPlayers=%d"), ExpectedPlayers);
	World->ServerTravel(GameMap.ToString() + Options);

	UE_LOG(LogTemp, Log, TEXT("Starting game on map: %s"), *GameMap.ToString());
}

void USessionSubsystem::GoBackToLobby()
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (!World || World->GetAuthGameMode() == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Only the server can start the game!"));
		return;
	}

	AGameMode* GameMode = Cast<AGameMode>(World->GetAuthGameMode());
	if (GameMode)
	{
		GameMode->bUseSeamlessTravel = true;
	}

	const FName GameMap("/Game/TP_Murder/Levels/Lvl_Hub");

	// Use seamless travel so PlayerControllers & PlayerStates persist
	FString Options(TEXT("?listen")); 
	World->ServerTravel(GameMap.ToString() + Options, false);

	UE_LOG(LogTemp, Log, TEXT("Starting game on map: %s"), *GameMap.ToString());
}

void USessionSubsystem::GoToMainMenu()
{
	UWorld* World = GetWorld();
	if (!World) return;

	const FName MainMenuMap("/Game/TP_Murder/Levels/Lvl_MainMenu");

	// Non-seamless travel: destroys connections and loads a fresh map
	// Clients and server will disconnect from multiplayer session
	World->ServerTravel(MainMenuMap.ToString(), true); // true = absolute, destroys session

	UE_LOG(LogTemp, Log, TEXT("Returning to Main Menu: %s"), *MainMenuMap.ToString());
}
