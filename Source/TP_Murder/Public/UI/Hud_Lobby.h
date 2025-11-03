// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TP_MurderCharacter.h"
#include "W_Lobby.h"
#include "GameFramework/HUD.h"
#include "Hud_Lobby.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API AHud_Lobby : public AHUD
{
	GENERATED_BODY()

public:

	// Called when the HUD is created
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	void RemoveWidget();
	
	/** The widget class to spawn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UW_Lobby> WidgetClass;

	void BindToPawn(ATP_MurderCharacter* PC);

	UFUNCTION()
	void OnInteractUpdated(bool bCanInteract,FString InteractableText);

protected:
	/** The actual widget instance */
	UPROPERTY()
	UW_Lobby* ActiveWidget;
	
};
