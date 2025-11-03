// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/EditableText.h"
#include "W_MainMenu.generated.h"

/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHostClicked);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJoinClicked, const FString&, ServerAddress);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnExitClicked);

UCLASS()
class TP_MURDER_API UW_MainMenu : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta = (BindWidget))
	UButton* HostButton;
    
	UPROPERTY(meta = (BindWidget))
	UButton* JoinButton;

	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton;

	UPROPERTY(meta = (BindWidget))
	UEditableText* AddressText;

	virtual void NativeConstruct() override;

public:
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnHostClicked OnHostClickedDelegate;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnJoinClicked OnJoinClickedDelegate;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnExitClicked OnExitClickedDelegate;
	
private:
	UFUNCTION()
	void OnHostClicked();

	UFUNCTION()
	void OnJoinClicked();

	UFUNCTION()
	void OnExitClicked();
};
