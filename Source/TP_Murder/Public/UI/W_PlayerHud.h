// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "W_InteractHint.h"
#include "W_Role.h"
#include "W_Tasks.h"
#include "W_Timer.h"
#include "Blueprint/UserWidget.h"
#include "W_PlayerHud.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API UW_PlayerHud : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	
	UFUNCTION(BlueprintCallable)
	void UpdateTaskProgress(int TaskDone, int TaskRequired) const;

	UFUNCTION(BlueprintCallable)
	void UpdateRole(EPlayerRole Role) const;

	UFUNCTION(BlueprintCallable)
	void UpdateInteractHint(bool bCanInteract, FString InteractHint) const;

	UPROPERTY(meta=(BindWidget))
	UW_InteractHint* InteractHintWidget;

	UPROPERTY(meta=(BindWidget))
	UW_Tasks* TasksWidget;

	UPROPERTY(meta=(BindWidget))
	UW_Role* RoleWidget;
	
	UPROPERTY(meta=(BindWidget))
	UW_Timer* TimerWidget;
	
};
