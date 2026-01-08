// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/W_ShootCooldown.h"

#include "TP_MurderCharacter.h"
#include "Components/TextBlock.h"

void UW_ShootCooldown::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (APlayerController* PC = GetOwningPlayer())
	{
		if (const ATP_MurderCharacter* Player = Cast<ATP_MurderCharacter>(PC->GetCharacter()))
		{

			float Remaining = Player->GetShootCooldownRemaining();
			UpdateTimerDisplay(Remaining);
		}
	}
}

void UW_ShootCooldown::UpdateTimerDisplay(float Remaining)
{
	if (!TimerLabel) return;

	int32 TotalSeconds = FMath::Max(FMath::RoundToInt(Remaining), 0);

	if (TotalSeconds > 0)
	{
		TimerLabel->SetVisibility(ESlateVisibility::Visible);
		
		// Format as SS
		TimerLabel->SetText(FText::FromString(FString::Printf(TEXT("%02d"), TotalSeconds)));
	}
	else
	{
		TimerLabel->SetVisibility(ESlateVisibility::Collapsed);
	}
}