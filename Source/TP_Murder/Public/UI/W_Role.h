// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Types/PlayerRoleTypes.h"
#include "W_Role.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API UW_Role : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void UpdateRole(EPlayerRole Role) const;

protected:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* RoleLabel;
	
};
