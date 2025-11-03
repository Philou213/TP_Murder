// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "W_InteractHint.h"
#include "W_Timer.h"
#include "Blueprint/UserWidget.h"
#include "W_Lobby.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API UW_Lobby : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable)
	void UpdateInteractHint(bool bCanInteract, FString InteractHint) const;

	UPROPERTY(meta=(BindWidget))
	UW_InteractHint* InteractHintWidget;

	UPROPERTY(meta=(BindWidget))
	UW_Timer* TimerWidget;
};
