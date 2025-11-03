// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/W_PlayerHud.h"

void UW_PlayerHud::NativeConstruct()
{
	Super::NativeConstruct();

	UpdateInteractHint(false, "");
}

void UW_PlayerHud::UpdateTaskProgress(const int TaskDone, const int TaskRequired) const
{
	if (TasksWidget)
	{
		TasksWidget->UpdateTaskProgress(TaskDone, TaskRequired);
	}
}

void UW_PlayerHud::UpdateRole(const EPlayerRole Role) const
{
	if (RoleWidget)
	{
		RoleWidget->UpdateRole(Role);
	}
}

void UW_PlayerHud::UpdateInteractHint(bool bCanInteract, FString InteractHint) const
{
	if (InteractHintWidget)
	{
		InteractHintWidget->ToggleInteractHint(bCanInteract, InteractHint);
	}
}

