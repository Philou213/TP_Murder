// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Hud_Transition.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API AHud_Transition : public AHUD
{
	GENERATED_BODY()

public:

	// Called when the HUD is created
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	void RemoveWidget();
	
	/** The widget class to spawn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> WidgetClass;


protected:
	/** The actual widget instance */
	UPROPERTY()
	UUserWidget* ActiveWidget;
	
};
