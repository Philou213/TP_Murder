// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "W_Tasks.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API UW_Tasks : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void UpdateTaskProgress(int TaskDone, int TaskRequired) const;

protected:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TaskText;
	
};
