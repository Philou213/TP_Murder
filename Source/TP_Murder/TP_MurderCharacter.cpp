// Copyright Epic Games, Inc. All Rights Reserved.

#include "TP_MurderCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TP_Murder.h"
#include "Public/Core/TP_Murder_PlayerState.h"
#include "Types/IInteractable.h"

ATP_MurderCharacter::ATP_MurderCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
}

void ATP_MurderCharacter::BeginPlay()
{
	Super::BeginPlay();

	SubscribeToPlayerState();
}

void ATP_MurderCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ATP_MurderCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ATP_MurderCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATP_MurderCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATP_MurderCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ATP_MurderCharacter::LookInput);

		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ATP_MurderCharacter::Interact);
	}
	else
	{
		UE_LOG(LogTP_Murder, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ATP_MurderCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	SubscribeToPlayerState();
	
}

void ATP_MurderCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	SubscribeToPlayerState();
}

void ATP_MurderCharacter::SubscribeToPlayerState()
{
	if (ATP_Murder_PlayerState* PS = Cast<ATP_Murder_PlayerState>(GetPlayerState()))
	{
		PS->OnColorUpdated.RemoveDynamic(this, &ATP_MurderCharacter::TintPlayer);
		PS->OnColorUpdated.AddDynamic(this, &ATP_MurderCharacter::TintPlayer);
		
		TintPlayer(PS->GetPlayerColor());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] SubscribeToPlayerState: PlayerState is null!"), *GetName());
	}
}


void ATP_MurderCharacter::SetOverlappingInteractable(AActor* Task)
{
	OverlappingTask = Task;

	if (OverlappingTask && OverlappingTask->GetClass()->ImplementsInterface(UInteractable::StaticClass()))
	{
		FString InteractionText = IInteractable::Execute_GetInteractionText(OverlappingTask);
		OnOverlapInteractableUpdate.Broadcast(true, InteractionText);
	}
	else
	{
		// Either null or not interactable
		OnOverlapInteractableUpdate.Broadcast(false, "");
	}
	
}

void ATP_MurderCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void ATP_MurderCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void ATP_MurderCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ATP_MurderCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void ATP_MurderCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void ATP_MurderCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

void ATP_MurderCharacter::Interact()
{
	if (OverlappingTask)
	{
		ServerInteract();
	}
}

void ATP_MurderCharacter::ServerInteract_Implementation()
{
		if (OverlappingTask)
		{
			if (IInteractable* Interactable = Cast<IInteractable>(OverlappingTask))
			{
				// Check for distance
				if (const float Distance = FVector::Dist(GetActorLocation(), OverlappingTask->GetActorLocation()); Distance < Interactable->GetInteractionRange())
					
				if (APlayerController* PC = Cast<APlayerController>(GetController()))
				{
					Interactable->OnInteract(PC);
				}
			}
		}
}

void ATP_MurderCharacter::TintPlayer(FColor NewColor)
{
	if (FirstPersonMesh)
	{
		FirstPersonMesh->SetVectorParameterValueOnMaterials(TEXT("Paint Tint"), FVector(NewColor));
	}

	if (GetMesh())
	{
		GetMesh()->SetVectorParameterValueOnMaterials(TEXT("Paint Tint"), FVector(NewColor));
	}
}
