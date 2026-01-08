// Copyright Epic Games, Inc. All Rights Reserved.


#include "TP_MurderPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "TP_MurderCameraManager.h"
#include "Core/MyNetworkSubsystem.h"
#include "Core/SessionSubsystem.h"
#include "UI/Hud_Murder.h"
#include "Widgets/Input/SVirtualJoystick.h"

ATP_MurderPlayerController::ATP_MurderPlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = ATP_MurderCameraManager::StaticClass();

	TimeSyncComponent = CreateDefaultSubobject<UTimeSyncComponent>(TEXT("TimeSyncComponent"));
}

void ATP_MurderPlayerController::Client_OnGameEnded_Implementation(int type)
{
	DisableInput(this);

	if (type == 1)
	{
		if (InnocentWidgetClass)
		{
			InnocentWidget = CreateWidget<UUserWidget>(this, InnocentWidgetClass);
			if (InnocentWidget)
			{
				InnocentWidget->AddToViewport(999);
			}
		}
	}
	else if (type == 2)
	{
		if (KillerWidgetClass)
		{
			KillerWidget = CreateWidget<UUserWidget>(this, KillerWidgetClass);
			if (KillerWidget)
			{
				KillerWidget->AddToViewport(999);
			}
		}
	}
}

void ATP_MurderPlayerController::ClientHandleDeath_Implementation()
{
	DisableInput(this);

	if (DeathWidgetClass)
	{
		DeathWidget = CreateWidget<UUserWidget>(this, DeathWidgetClass);
		if (DeathWidget)
		{
			DeathWidget->AddToViewport(999);
		}
	}
}

void ATP_MurderPlayerController::Client_ReceiveVisibleRoles_Implementation(const TArray<APlayerState*>& Targets,
                                                                           const TArray<uint8>& VisibleRoles)
{
	if (Targets.Num() != VisibleRoles.Num()) return;

	ATP_Murder_PlayerState* LocalPS = Cast<ATP_Murder_PlayerState>(PlayerState);
	if (!LocalPS) return;

	for (int32 i = 0; i < Targets.Num(); ++i)
	{
		ATP_Murder_PlayerState* Target = Cast<ATP_Murder_PlayerState>(Targets[i]);
		if (!Target) continue;
		EPlayerRole VisibleRole = static_cast<EPlayerRole>(VisibleRoles[i]);
		LocalPS->VisibleRolesMap.Add(Target, VisibleRole);

		/* Only for debugging / showcase
		FString RoleName;
		switch (VisibleRole)
		{
		case EPlayerRole::Traitor: RoleName = TEXT("Traitor"); break;
		case EPlayerRole::Innocent: RoleName = TEXT("Innocent"); break;
		case EPlayerRole::Dead: RoleName = TEXT("Dead"); break;
		default: RoleName = TEXT("Unknown"); break;
		}

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Yellow,
				FString::Printf(TEXT("Visible role for %s: %s"), *Target->GetPlayerName(), *RoleName));
		}*/
	}
}


void ATP_MurderPlayerController::BeginPlay()
{
	Super::BeginPlay();

	StartRegister();
}

void ATP_MurderPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!SVirtualJoystick::ShouldDisplayTouchInterface())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}

			if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
			{
				EnhancedInput->BindAction(PauseAction, ETriggerEvent::Started, this, &ATP_MurderPlayerController::TogglePause);
			}
		}
		
	}
	
}

void ATP_MurderPlayerController::PostSeamlessTravel()
{
	Super::PostSeamlessTravel();

	StartRegister();
}

void ATP_MurderPlayerController::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	if (AHud_Murder* HUD = Cast<AHud_Murder>(GetHUD()))
	{
		HUD->BindToPlayerState(GetPlayerState<ATP_Murder_PlayerState>());
	}
}

void ATP_MurderPlayerController::StartRegister()
{
	if (UMyNetworkSubsystem* Subsystem = GetWorld()->GetSubsystem<UMyNetworkSubsystem>())
	{
		Subsystem->RegisterController(this);
	}
}

void ATP_MurderPlayerController::TogglePause()
{
	if (USessionSubsystem* Subsystem = GetGameInstance()->GetSubsystem<USessionSubsystem>())
	{
		Subsystem->GoToMainMenu();
	}
}

