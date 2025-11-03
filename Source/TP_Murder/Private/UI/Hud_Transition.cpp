// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Hud_Transition.h"

#include "Blueprint/UserWidget.h"

void AHud_Transition::BeginPlay()
{
	Super::BeginPlay();

	if (WidgetClass && GetOwningPlayerController())
	{
		ActiveWidget = CreateWidget<UUserWidget>(GetOwningPlayerController(), WidgetClass);
		if (ActiveWidget)
		{
			ActiveWidget->AddToViewport();
		}
	}
}

void AHud_Transition::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	RemoveWidget();
}

void AHud_Transition::RemoveWidget()
{
	if (ActiveWidget)
	{
		ActiveWidget->RemoveFromParent();
		ActiveWidget = nullptr;
	}
}
