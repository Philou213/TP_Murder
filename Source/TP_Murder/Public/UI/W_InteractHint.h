// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_InteractHint.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API UW_InteractHint : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void ToggleInteractHint(bool bIsDisplayed, FString InteractHintText) const;

protected:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* InteractLabel;
	
};
