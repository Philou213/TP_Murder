// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_Timer.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API UW_Timer : public UUserWidget
{
	GENERATED_BODY()

public:
	void UpdateTimerDisplay(float Remaining);
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
protected:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TimerLabel;
	
};
