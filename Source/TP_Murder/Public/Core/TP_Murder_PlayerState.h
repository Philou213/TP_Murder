// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Public/Types/PlayerRoleTypes.h"
#include "TP_Murder_PlayerState.generated.h"

/**
 * 
 */
UCLASS()
class TP_MURDER_API ATP_Murder_PlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	UPROPERTY(ReplicatedUsing=OnRep_PlayerRole, VisibleAnywhere, BlueprintReadOnly, Category="Role")
	EPlayerRole PlayerRole = EPlayerRole::Unknown;

	UPROPERTY(ReplicatedUsing=OnRep_PlayerColor, VisibleAnywhere, BlueprintReadOnly, Category ="Skin")
	FColor PlayerColor = FColor::White;

	UPROPERTY()
	float Ping = 0;

	UPROPERTY()
	float ClockOffset = 0;

	UFUNCTION()
	void OnRep_PlayerRole();

	UFUNCTION()
	void OnRep_PlayerColor();

	UFUNCTION()
	void SetPlayerRole(EPlayerRole NewRole);

	UFUNCTION()
	void SetPlayerColor(FColor NewColor);

	UFUNCTION()
	EPlayerRole GetPlayerRole() const { return PlayerRole;}

	UFUNCTION()
	FColor GetPlayerColor() const { return PlayerColor;}
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRoleUpdated, EPlayerRole, PlayerRole);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnColorUpdated, FColor, PlayerColor);

	UPROPERTY(BlueprintAssignable)
	FOnRoleUpdated OnRoleUpdated;

	UPROPERTY(BlueprintAssignable)
	FOnColorUpdated OnColorUpdated;

	bool bIsDead = false;

	TMap<TWeakObjectPtr<ATP_Murder_PlayerState>, EPlayerRole> VisibleRolesMap;

	// Use to get the visible role for a player
	EPlayerRole GetVisibleRoleFor(const ATP_Murder_PlayerState* Target);

protected:
	virtual void CopyProperties(APlayerState* PlayerState) override;
	
	
};

