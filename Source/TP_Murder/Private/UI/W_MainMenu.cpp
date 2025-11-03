// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/W_MainMenu.h"

void UW_MainMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (HostButton)
	{
		HostButton->OnClicked.AddDynamic(this, &UW_MainMenu::OnHostClicked);
	}

	if (JoinButton)
	{
		JoinButton->OnClicked.AddDynamic(this, &UW_MainMenu::OnJoinClicked);
	}

	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UW_MainMenu::OnExitClicked);
	}
}

void UW_MainMenu::OnHostClicked()
{
	OnHostClickedDelegate.Broadcast();
}

void UW_MainMenu::OnJoinClicked()
{
	const FString Address = AddressText->GetText().ToString();
	OnJoinClickedDelegate.Broadcast(Address);
}

void UW_MainMenu::OnExitClicked()
{
	OnExitClickedDelegate.Broadcast();
}
