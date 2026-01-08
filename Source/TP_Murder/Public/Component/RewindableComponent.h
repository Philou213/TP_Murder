// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "RewindableComponent.generated.h"

/**
 * 
 */
UCLASS(ClassGroup=(Network), meta=(BlueprintSpawnableComponent))
class TP_MURDER_API URewindableComponent : public UCapsuleComponent
{
	GENERATED_BODY()

public:
	URewindableComponent();

	virtual void BeginPlay() override;
	
};
