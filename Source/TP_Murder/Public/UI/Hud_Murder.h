// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TP_MurderCharacter.h"
#include "W_PlayerHud.h"
#include "Core/TP_Murder_GameState.h"
#include "Core/TP_Murder_PlayerState.h"
#include "GameFramework/HUD.h"
#include "Hud_Murder.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API AHud_Murder : public AHUD
{
	GENERATED_BODY()

public:
	// Called when the HUD is created
	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** The widget class to spawn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UW_PlayerHud> WidgetClass;

protected:
	/** The actual widget instance */
	UPROPERTY()
	UW_PlayerHud* ActiveWidget;

public:
	/** Remove the widget from the viewport */
	UFUNCTION(BlueprintCallable)
	void RemoveWidget();
	void BindToGameState(ATP_Murder_GameState* GS);
	void BindToPlayerState(ATP_Murder_PlayerState* PS);
	void BindToPawn(ATP_MurderCharacter* PC);

	UFUNCTION()
	void OnRoleUpdated(EPlayerRole PlayerRole);

	UFUNCTION()
	void OnTaskUpdated(int TaskDone, int TaskRequired);

	UFUNCTION()
	void OnInteractUpdated(bool bCanInteract,FString InteractableText);
};
