// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Hud_Lobby.h"

#include "TP_MurderPlayerController.h"
#include "Blueprint/UserWidget.h"

void AHud_Lobby::BeginPlay()
{
	Super::BeginPlay();

	if (WidgetClass && GetOwningPlayerController())
	{
		ActiveWidget = CreateWidget<UW_Lobby>(GetOwningPlayerController(), WidgetClass);
		if (ActiveWidget)
		{
			ActiveWidget->AddToViewport();
		}
	}

	if (APlayerController* PC = GetOwningPlayerController())
	{
		// Bind to Pawn
		if (ATP_MurderCharacter* PCChar = PC->GetPawn<ATP_MurderCharacter>())
		{
			BindToPawn(PCChar);
		}
	}
}

void AHud_Lobby::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	RemoveWidget();
}

void AHud_Lobby::RemoveWidget()
{
	if (ActiveWidget)
	{
		ActiveWidget->RemoveFromParent();
		ActiveWidget = nullptr;
	}
}

void AHud_Lobby::BindToPawn(ATP_MurderCharacter* PC)
{
	if (!PC) return;

	PC->OnOverlapInteractableUpdate.RemoveDynamic(this, &AHud_Lobby::OnInteractUpdated);
	PC->OnOverlapInteractableUpdate.AddDynamic(this, &AHud_Lobby::OnInteractUpdated);
}

void AHud_Lobby::OnInteractUpdated(bool bCanInteract, FString InteractableText)
{
	ActiveWidget->UpdateInteractHint(bCanInteract, InteractableText);
}
