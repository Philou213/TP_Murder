// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/W_InteractHint.h"

#include "Components/TextBlock.h"

void UW_InteractHint::ToggleInteractHint(bool bIsDisplayed, FString InteractHintText) const
{
	if (InteractLabel)
	{
		InteractLabel->SetVisibility(bIsDisplayed ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
		InteractLabel->SetText(FText::FromString(InteractHintText));
	}
}
