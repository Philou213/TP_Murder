// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/W_Role.h"

#include "Components/TextBlock.h"

void UW_Role::UpdateRole(EPlayerRole Role) const
{
	if (!RoleLabel) return;

	const UEnum* EnumPtr = StaticEnum<EPlayerRole>();
	if (!EnumPtr) return;

	const FText RoleText = EnumPtr->GetDisplayNameTextByValue((int64)Role);
	
	RoleLabel->SetText(RoleText);
}
