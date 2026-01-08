// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Component/RewindableComponent.h"
#include "GameFramework/Character.h"
#include "Items/PlayerTask.h"
#include "Logging/LogMacros.h"
#include "Types/PlayerRoleTypes.h"
#include "TP_MurderCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A basic first person character
 */
UCLASS(abstract)
class ATP_MurderCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* MouseLookAction;

	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* InteractAction;

	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* ShootAction;
	
public:
	ATP_MurderCharacter();

	virtual void BeginPlay() override;

	void SetOverlappingInteractable(AActor* Task);

	UFUNCTION(Client, Reliable)
	void SetMinigameOpened(bool Opened);
	void ResetShootCooldown();

	UFUNCTION(BlueprintCallable)
	float GetShootCooldownRemaining() const;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMinigameWindowStateChanged, bool, Opened);
	
	UPROPERTY(BlueprintAssignable)
	FOnMinigameWindowStateChanged OnMinigameWindowStateChanged;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnOverlapInteractableUpdate, bool, bIsOverlapping, FString, InteractionText);

	UPROPERTY(BlueprintAssignable)
	FOnOverlapInteractableUpdate OnOverlapInteractableUpdate;

protected:

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Handles aim inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

	UFUNCTION(BlueprintCallable, Category="Input")
	void Interact();

	UFUNCTION(BlueprintCallable, Category="Input")
	void Shoot();

	UFUNCTION(Server, Reliable)
	void ServerInteract();

	UFUNCTION(Server, Reliable, BlueprintCallable)
	void ServerCompleteTask();
	
	UFUNCTION(Server, Reliable)
	void ServerShoot(float Time, FVector Start, FVector Rotation, AActor* Target,float MaxRange);

	UFUNCTION(Server, Reliable)
	void SetShootCooldown();




protected:

	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	virtual void OnRep_PlayerState() override;
	virtual void PossessedBy(AController* NewController) override;
	

public:
	UFUNCTION(Server, Reliable)
	void ActivateOneTimeShot(bool activate = true);
	
	
	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Network")
	URewindableComponent* RewindableComponent;

	UPROPERTY(Replicated, BlueprintReadOnly, Category="Shoot")
	float ShootCooldownEndTime = 0.f;

	UPROPERTY(EditAnywhere, Category="Shoot")
	float ShootMaxRange = 1000.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Shoot")
    float ShootCooldown = 20.0f;

	UFUNCTION()
	void TintPlayer(FColor NewColor);

	UFUNCTION()
	void RoleUpdated(EPlayerRole NewRole);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	void TryActiveOneTimeShot();
	
private:
	AActor* OverlappingTask;

	void SubscribeToPlayerState();
	

	UPROPERTY(Replicated)
	bool bCanShoot;
	
	UPROPERTY(Replicated)
    bool bIsOneTimeShot;

	FTimerHandle ShootCooldownTimerHandle;
};

