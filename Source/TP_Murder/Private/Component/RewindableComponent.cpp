// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/RewindableComponent.h"

#include "Core/RewindSubsystem.h"

URewindableComponent::URewindableComponent()
{
}

void URewindableComponent::BeginPlay()
{
	Super::BeginPlay();

	// Only server
	if (GetNetMode() != NM_Client)
	{
		URewindSubsystem* RewindSubsystem = GetWorld()->GetSubsystem<URewindSubsystem>();
		if (RewindSubsystem)
		{
			RewindSubsystem->AddRewindableActor(GetOwner(), this);
		}
	}
}
