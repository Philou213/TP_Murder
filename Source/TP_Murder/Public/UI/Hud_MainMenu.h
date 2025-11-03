// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "W_MainMenu.h"
#include "GameFramework/HUD.h"
#include "Hud_MainMenu.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API AHud_MainMenu : public AHUD
{
	GENERATED_BODY()

public:

	// Called when the HUD is created
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	void RemoveWidget();
	
	/** The widget class to spawn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UW_MainMenu> WidgetClass;

	UFUNCTION()
	void OnHostClicked();
	UFUNCTION()
	void OnJoinClicked(const FString& ServerAddress);
	UFUNCTION()
	void OnExitClicked();

protected:
	/** The actual widget instance */
	UPROPERTY()
	UW_MainMenu* ActiveWidget;
};
