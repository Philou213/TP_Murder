// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Hud_Murder.h"

#include "TP_MurderCharacter.h"
#include "Core/TP_Murder_GameState.h"
#include "Core/TP_Murder_PlayerState.h"

void AHud_Murder::BeginPlay()
{
	Super::BeginPlay();

	if (WidgetClass && GetOwningPlayerController())
	{
		ActiveWidget = CreateWidget<UW_PlayerHud>(GetOwningPlayerController(), WidgetClass);
		if (ActiveWidget)
		{
			ActiveWidget->AddToViewport();
		}
	}

	if (APlayerController* PC = GetOwningPlayerController())
	{
		// Bind to PlayerState
		if (ATP_Murder_PlayerState* PS = PC->GetPlayerState<ATP_Murder_PlayerState>())
		{
			BindToPlayerState(PS);
		}

		// Bind to Pawn
		if (ATP_MurderCharacter* PCChar = PC->GetPawn<ATP_MurderCharacter>())
		{
			BindToPawn(PCChar);
		}
	}

	BindToGameState(GetWorld()->GetGameState<ATP_Murder_GameState>());
}

void AHud_Murder::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	RemoveWidget();
}

void AHud_Murder::RemoveWidget()
{
	if (ActiveWidget)
	{
		ActiveWidget->RemoveFromParent();
		ActiveWidget = nullptr;
	}
}

void AHud_Murder::BindToGameState(ATP_Murder_GameState* GS)
{
	if (!GS) return;

	GS->OnTasksUpdated.AddDynamic(this, &AHud_Murder::OnTaskUpdated);
	OnTaskUpdated(GS->NbTasksDone, GS->NbTasksRequired);
}

void AHud_Murder::BindToPlayerState(ATP_Murder_PlayerState* PS)
{
	if (!PS) return;

	PS->OnRoleUpdated.RemoveDynamic(this, &AHud_Murder::OnRoleUpdated);
	PS->OnRoleUpdated.AddDynamic(this, &AHud_Murder::OnRoleUpdated);

	OnRoleUpdated(PS->GetPlayerRole());
}

void AHud_Murder::BindToPawn(ATP_MurderCharacter* PC)
{
	if (!PC) return;

	PC->OnOverlapInteractableUpdate.RemoveDynamic(this, &AHud_Murder::OnInteractUpdated);
	PC->OnOverlapInteractableUpdate.AddDynamic(this, &AHud_Murder::OnInteractUpdated);
}

void AHud_Murder::OnRoleUpdated(EPlayerRole PlayerRole)
{
	if (ActiveWidget) ActiveWidget->UpdateRole(PlayerRole);
}

void AHud_Murder::OnTaskUpdated(int TaskDone, int TaskRequired)
{
	if (ActiveWidget) ActiveWidget->UpdateTaskProgress(TaskDone, TaskRequired);
}

void AHud_Murder::OnInteractUpdated(bool bCanInteract, FString InteractableText)
{
	if (ActiveWidget) ActiveWidget->UpdateInteractHint(bCanInteract, InteractableText);
}



