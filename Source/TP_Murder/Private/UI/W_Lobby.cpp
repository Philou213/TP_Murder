// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/W_Lobby.h"

void UW_Lobby::NativeConstruct()
{
	Super::NativeConstruct();

	UpdateInteractHint(false, "");
}

void UW_Lobby::UpdateInteractHint(const bool bCanInteract, const FString InteractHint) const
{
	if (InteractHintWidget)
	{
		InteractHintWidget->ToggleInteractHint(bCanInteract, InteractHint);
	}
}
