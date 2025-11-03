// IInteractable.h
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IInteractable.generated.h"

UINTERFACE(MinimalAPI)
class UInteractable : public UInterface
{
	GENERATED_BODY()
};

class IInteractable
{
	GENERATED_BODY()

public:
	virtual void OnInteract(APlayerController* Player) = 0;
	
	virtual bool CanInteract(APlayerController* Player) { return true; }

	virtual float GetInteractionRange() const = 0;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Interactable")
	FString GetInteractionText();
	
};
