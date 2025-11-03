// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerRoleTypes.generated.h"

UENUM(BlueprintType)
enum class EPlayerRole : uint8
{
	Innocent UMETA(DisplayName="Innocent"),
	Traitor  UMETA(DisplayName="Traitor"),
	Dead     UMETA(DisplayName="Dead"),
	Unknown  UMETA(DisplayName="Unknown"),
};