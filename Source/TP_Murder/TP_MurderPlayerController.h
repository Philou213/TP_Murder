// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "TP_MurderCharacter.h"
#include "Component/TimeSyncComponent.h"
#include "Core/TP_Murder_PlayerState.h"
#include "GameFramework/PlayerController.h"
#include "UI/W_MainMenu.h"
#include "UI/W_PlayerHud.h"
#include "TP_MurderPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;

/**
 *  Simple first person Player Controller
 *  Manages the input mapping context.
 *  Overrides the Player Camera Manager class.
 */
UCLASS(abstract)
class TP_MURDER_API ATP_MurderPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

	/** Constructor */
	ATP_MurderPlayerController();

	UFUNCTION(Client, Reliable)
	void Client_ReceiveVisibleRoles(const TArray<APlayerState*>& Targets, const TArray<uint8>& VisibleRoles);

	UFUNCTION(Client, Reliable)
	void ClientHandleDeath();

	UFUNCTION(Client, Reliable)
	void Client_OnGameEnded(int type);

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> DeathWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> InnocentWidgetClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="UI")
	TSubclassOf<UUserWidget> KillerWidgetClass;
protected:

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Network")
	UTimeSyncComponent* TimeSyncComponent;

	/** Pointer to the mobile controls widget */
	TObjectPtr<UUserWidget> MobileControlsWidget;

	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* PauseAction;
	
	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;

	virtual void PostSeamlessTravel() override;

	virtual void OnRep_PlayerState() override;

private:
	void StartRegister();
	
	void TogglePause();

	UPROPERTY()
	UUserWidget* DeathWidget;

	UPROPERTY()
	UUserWidget* InnocentWidget;

	UPROPERTY()
	UUserWidget* KillerWidget;
};
