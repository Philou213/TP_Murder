// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/W_Timer.h"

#include "Components/TextBlock.h"
#include "Core/Lobby_GameState.h"
#include "Core/TP_Murder_GameState.h"
#include "Core/TP_Murder_PlayerState.h"


void UW_Timer::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (APlayerController* PC = GetOwningPlayer())
	{
		if (const ATP_Murder_PlayerState* PS = PC->GetPlayerState<ATP_Murder_PlayerState>())
		{
			if (const ALobby_GameState* GS = GetWorld()->GetGameState<ALobby_GameState>())
			{
				float Remaining = GS->GetRemainingTime(PS->ClockOffset);
				UpdateTimerDisplay(Remaining);
			}
			if (const ATP_Murder_GameState* GS = GetWorld()->GetGameState<ATP_Murder_GameState>())
			{
				float Remaining = GS->GetRemainingTime(PS->ClockOffset);
				UpdateTimerDisplay(Remaining);
			}
		}
	}
}

void UW_Timer::UpdateTimerDisplay(float Remaining)
{
	if (!TimerLabel) return;

	int32 TotalSeconds = FMath::Max(FMath::RoundToInt(Remaining), 0);

	if (TotalSeconds > 0)
	{
		TimerLabel->SetVisibility(ESlateVisibility::Visible);
		
		int32 Minutes = TotalSeconds / 60;
		int32 Seconds = TotalSeconds % 60;

		// Format as MM:SS
		TimerLabel->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds)));
	}
	else
	{
		TimerLabel->SetVisibility(ESlateVisibility::Collapsed);
	}
}
