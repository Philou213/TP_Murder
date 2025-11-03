// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/W_Tasks.h"

#include "Components/TextBlock.h"

void UW_Tasks::UpdateTaskProgress(const int TaskDone, const int TaskRequired) const
{
	if (!TaskText) return;

	const FString Text = FString::Printf(TEXT("%d / %d"), TaskDone, TaskRequired);
	TaskText->SetText(FText::FromString(Text));
}
