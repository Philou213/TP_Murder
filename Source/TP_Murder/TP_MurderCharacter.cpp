// Copyright Epic Games, Inc. All Rights Reserved.

#include "TP_MurderCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "ShooterAIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TP_Murder.h"
#include "TP_MurderPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Core/RewindSubsystem.h"
#include "Core/TP_Murder_GameState.h"
#include "Net/UnrealNetwork.h"
#include "Public/Core/TP_Murder_PlayerState.h"
#include "Types/IInteractable.h"

ATP_MurderCharacter::ATP_MurderCharacter()
{
	bReplicates = true;
	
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

	RewindableComponent = CreateDefaultSubobject<URewindableComponent>(TEXT("RewindableComponent"));
	RewindableComponent->InitCapsuleSize(55.f, 96.0f);
	RewindableComponent->SetRelativeLocation(FVector(0,0,0));
	RewindableComponent->SetHiddenInGame(true);
	RewindableComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	RewindableComponent->SetupAttachment(GetCapsuleComponent());
}

void ATP_MurderCharacter::BeginPlay()
{
	Super::BeginPlay();
	bCanShoot = false;
	SubscribeToPlayerState();
}


void ATP_MurderCharacter::SetShootCooldown_Implementation()
{
	bCanShoot = false;

	const float Now = GetWorld()->GetTimeSeconds();
	ShootCooldownEndTime = Now + ShootCooldown;

	GetWorld()->GetTimerManager().SetTimer(
		ShootCooldownTimerHandle,
		this,
		&ATP_MurderCharacter::ResetShootCooldown,
		ShootCooldown,
		false
	);
}

void ATP_MurderCharacter::ActivateOneTimeShot_Implementation(bool activate)
{
	if (!activate)
	{
		bIsOneTimeShot = false;
		return;
	}
	ATP_Murder_PlayerState* Murder_PlayerState = Cast<ATP_Murder_PlayerState>(GetPlayerState());
	if (Murder_PlayerState && Murder_PlayerState->GetPlayerRole() != EPlayerRole::Innocent) return;
	bIsOneTimeShot = true;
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

		EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Triggered, this, &ATP_MurderCharacter::Shoot);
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

		PS->OnRoleUpdated.RemoveDynamic(this, &ATP_MurderCharacter::RoleUpdated);
		PS->OnRoleUpdated.AddDynamic(this, &ATP_MurderCharacter::RoleUpdated);

		RoleUpdated(PS->GetPlayerRole());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] SubscribeToPlayerState: PlayerState is null!"), *GetName());
	}
}

void ATP_MurderCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ATP_MurderCharacter,ShootCooldownEndTime);
	DOREPLIFETIME(ATP_MurderCharacter, bIsOneTimeShot)
	DOREPLIFETIME(ATP_MurderCharacter, bCanShoot);
}

void ATP_MurderCharacter::TryActiveOneTimeShot()
{
	if (HasAuthority())
	{
		ActivateOneTimeShot_Implementation(true);
	}
	else
	{
		ActivateOneTimeShot();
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

void ATP_MurderCharacter::ResetShootCooldown()
{
	bCanShoot = true;
}

float ATP_MurderCharacter::GetShootCooldownRemaining() const
{
	if (ATP_Murder_PlayerState* PS = Cast<ATP_Murder_PlayerState>(GetPlayerState()))
	{
		const float ServerTimeEstimate = GetWorld()->GetRealTimeSeconds() + PS->ClockOffset;

		const float Remaining = ShootCooldownEndTime - ServerTimeEstimate;

		return FMath::Max(0.f, Remaining);
	}
	return FMath::Max(0.f, ShootCooldownEndTime - GetWorld()->GetRealTimeSeconds());
}

void ATP_MurderCharacter::SetMinigameOpened_Implementation(bool Opened)
{
	OnMinigameWindowStateChanged.Broadcast(Opened);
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

void ATP_MurderCharacter::Shoot()
{
	if (!bCanShoot && !bIsOneTimeShot) return;
	/*ATP_Murder_PlayerState* Murder_PlayerState = Cast<ATP_Murder_PlayerState>(GetPlayerState());
	if (Murder_PlayerState && Murder_PlayerState->GetPlayerRole() != EPlayerRole::Traitor) return;*/
	UCameraComponent* FPSCamera = GetFirstPersonCameraComponent();
	FVector Start = FPSCamera->GetComponentLocation();
	FVector Forward = FPSCamera->GetForwardVector();
	FVector End = Start + Forward * ShootMaxRange;

	FHitResult HitResult;
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		Start,
		End,
		ECC_Visibility,
		CollisionParams);

	if (bHit)
	{
		DrawDebugLine(GetWorld(), Start, HitResult.Location, FColor::Red, false, 2.f, 0, 2.f);
		UE_LOG(LogTemp, Warning, TEXT("Hit: %s"), *HitResult.GetActor()->GetName());

		URewindableComponent* RewindComp = HitResult.GetActor()->FindComponentByClass<URewindableComponent>();
		if (RewindComp)
		{
			ATP_Murder_PlayerState* PS = Cast<ATP_Murder_PlayerState>(GetPlayerState());
			if (PS)
			{
				float ServerTime = GetWorld()->GetRealTimeSeconds() + PS->ClockOffset;
				ServerShoot(ServerTime,Start,Forward,HitResult.GetActor(), ShootMaxRange);
			}
		}
	}

	else DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 2.f, 0, 2.f);

	if (bCanShoot) SetShootCooldown();
	if (bIsOneTimeShot) ActivateOneTimeShot(false);
}

void ATP_MurderCharacter::ServerCompleteTask_Implementation()
{
	const EPlayerRole PlayerRole = Cast<ATP_Murder_PlayerState>(GetPlayerState())->PlayerRole;
	Cast<ATP_Murder_GameState>(GetWorld()->GetGameState())->AddTaskDone(PlayerRole == EPlayerRole::Innocent ? 1 : -1);
}

void ATP_MurderCharacter::ServerShoot_Implementation(float Time, FVector Start, FVector Rotation, AActor* Target, float MaxRange)
{
	URewindSubsystem* RewindSubsystem =  GetWorld()->GetSubsystem<URewindSubsystem>();
	if (RewindSubsystem)
	{
		bool ShotConfirmed = RewindSubsystem->IsShotConfirmed(Time, Start, Rotation, this, Target, MaxRange);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
			-1,
			2.0f,
			FColor::Green,
			FString::Printf(TEXT("Server: Shot %s"), ShotConfirmed ? TEXT("true") : TEXT("false"))
);
		}

		if (ShotConfirmed)
		{
			if (ATP_MurderCharacter* victime = Cast<ATP_MurderCharacter>(Target))
			{
				if (ATP_MurderPlayerController* PC = Cast<ATP_MurderPlayerController>(victime->GetController()))
				{
					PC->ClientHandleDeath();
				}
				if (ATP_Murder_GameState* GS = Cast<ATP_Murder_GameState>(GetWorld()->GetGameState()))
				{
					if (ATP_Murder_PlayerState* PS = Cast<ATP_Murder_PlayerState>(victime->GetPlayerState()))
					{
						if (PS->GetPlayerRole() == EPlayerRole::Innocent) GS->SetNbInnnocentsAlive(GS->GetNbInnocentsAlive() - 1);
					}
				}
				victime->Destroy();
			}
		}
	}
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

void ATP_MurderCharacter::RoleUpdated(EPlayerRole NewRole)
{
	if (NewRole == EPlayerRole::Traitor) SetShootCooldown();

	else
	{
		bCanShoot = false;
		ShootCooldownEndTime = 0;
		GetWorld()->GetTimerManager().ClearTimer(ShootCooldownTimerHandle);
	}
}
