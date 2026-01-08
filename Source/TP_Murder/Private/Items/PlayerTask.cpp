// Fill out your copyright notice in the Description page of Project Settings.

#include "Public/Items/PlayerTask.h"

#include "TP_MurderCharacter.h"
#include "TP_MurderPlayerController.h"
#include "Core/TP_Murder_GameState.h"
#include "Core/TP_Murder_PlayerState.h"
#include "GameFramework/Character.h"

// Sets default values
APlayerTask::APlayerTask()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	TaskCollider = CreateDefaultSubobject<UBoxComponent>(TEXT("TaskCollider"));
	RootComponent = TaskCollider;
	TaskCollider->SetBoxExtent(FVector(50.f,50.f,50.f));
	TaskCollider->SetCollisionProfileName(TEXT("BlockAll"));

	// Mesh attaches to collider
	TaskMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TaskMesh"));
	TaskMesh->SetupAttachment(RootComponent);

	// Interaction area
	InteractionArea = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionArea"));
	InteractionArea->SetupAttachment(RootComponent);
	InteractionArea->SetSphereRadius(InteractionRange);
	InteractionArea->SetCollisionProfileName(TEXT("Trigger"));
	InteractionArea->OnComponentBeginOverlap.AddDynamic(this, &APlayerTask::OnInteractionOverlapBegin);
	InteractionArea->OnComponentEndOverlap.AddDynamic(this, &APlayerTask::OnInteractionOverlapEnd);

}

// Called when the game starts or when spawned
void APlayerTask::BeginPlay()
{
	Super::BeginPlay();
	InteractionArea->SetSphereRadius(InteractionRange);
}

void APlayerTask::OnInteractionOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ATP_MurderCharacter* Player = Cast<ATP_MurderCharacter>(OtherActor);
	if (Player)
	{
		Player->SetOverlappingInteractable(this);
	}
}

void APlayerTask::OnInteractionOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ATP_MurderCharacter* Player = Cast<ATP_MurderCharacter>(OtherActor);
	if (Player)
	{
		Player->SetOverlappingInteractable(nullptr);
		Player->SetMinigameOpened(false);
	}
}

void APlayerTask::OnInteract(APlayerController* PlayerController)
{
	if (HasAuthority())
	{
		ATP_MurderCharacter* Player = Cast<ATP_MurderCharacter>(PlayerController->GetCharacter());
		Player->SetMinigameOpened(true);
		/*
		if (ATP_Murder_GameState* GS = GetWorld()->GetGameState<ATP_Murder_GameState>())
		{
			if (const ATP_Murder_PlayerState* PS = Player->GetPlayerState<ATP_Murder_PlayerState>())
			{
				const EPlayerRole PlayerRole = PS->GetPlayerRole();
				const int Amount = (PlayerRole == EPlayerRole::Innocent) ? 1 : -1;
				GS->AddTaskDone(Amount);
			}
		}*/
	}
}

