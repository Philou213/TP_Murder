// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Hud_MainMenu.h"

#include "Core/SessionSubsystem.h"
#include "Kismet/KismetSystemLibrary.h"

void AHud_MainMenu::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetOwningPlayerController();
	if (!PC) return;

	if (WidgetClass && GetOwningPlayerController())
	{
		ActiveWidget = CreateWidget<UW_MainMenu>(GetOwningPlayerController(), WidgetClass);
		if (ActiveWidget)
		{
			ActiveWidget->AddToViewport();

			ActiveWidget->OnHostClickedDelegate.AddDynamic(this, &AHud_MainMenu::OnHostClicked);
			ActiveWidget->OnJoinClickedDelegate.AddDynamic(this, &AHud_MainMenu::OnJoinClicked);
			ActiveWidget->OnExitClickedDelegate.AddDynamic(this, &AHud_MainMenu::OnExitClicked);
		}
	}

	PC->bShowMouseCursor = true;
	FInputModeUIOnly InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock); // or LockAlways if you prefer
	PC->SetInputMode(InputMode);
	
}

void AHud_MainMenu::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	APlayerController* PC = GetOwningPlayerController();
	if (PC)
	{
		// Reset input mode to game only and hide cursor
		PC->bShowMouseCursor = false;
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
	}


	RemoveWidget();
}

void AHud_MainMenu::RemoveWidget()
{
	if (ActiveWidget)
	{
		ActiveWidget->RemoveFromParent();
		ActiveWidget = nullptr;
	}
}

void AHud_MainMenu::OnHostClicked()
{
	if (USessionSubsystem* Subsystem = GetGameInstance()->GetSubsystem<USessionSubsystem>())
	{
		Subsystem->HostGame();
	}
}

void AHud_MainMenu::OnJoinClicked(const FString& ServerAddress)
{
	if (USessionSubsystem* Subsystem = GetGameInstance()->GetSubsystem<USessionSubsystem>())
	{
		Subsystem->JoinGame(ServerAddress);
	}
}

void AHud_MainMenu::OnExitClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, true);
}
