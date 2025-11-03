// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/LobbyStartGame.h"

#include "TP_MurderCharacter.h"
#include "Core/SessionSubsystem.h"

// Sets default values
ALobbyStartGame::ALobbyStartGame()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Collider = CreateDefaultSubobject<UBoxComponent>(TEXT("Collider"));
	RootComponent = Collider;
	Collider->SetBoxExtent(FVector(50.f,50.f,50.f));
	Collider->SetCollisionProfileName(TEXT("BlockAll"));

	// Mesh attaches to collider
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);

	// Interaction area
	InteractionArea = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionArea"));
	InteractionArea->SetupAttachment(RootComponent);
	InteractionArea->SetSphereRadius(InteractionRange);
	InteractionArea->SetCollisionProfileName(TEXT("Trigger"));
	InteractionArea->OnComponentBeginOverlap.AddDynamic(this, &ALobbyStartGame::OnInteractionOverlapBegin);
	InteractionArea->OnComponentEndOverlap.AddDynamic(this, &ALobbyStartGame::OnInteractionOverlapEnd);

}

// Called when the game starts or when spawned
void ALobbyStartGame::BeginPlay()
{
	Super::BeginPlay();
	InteractionArea->SetSphereRadius(InteractionRange);
}

void ALobbyStartGame::OnInteractionOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ATP_MurderCharacter* Player = Cast<ATP_MurderCharacter>(OtherActor);
	if (Player)
	{
		Player->SetOverlappingInteractable(this);
	}
}

void ALobbyStartGame::OnInteractionOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ATP_MurderCharacter* Player = Cast<ATP_MurderCharacter>(OtherActor);
	if (Player)
	{
		Player->SetOverlappingInteractable(nullptr);
	}
}

void ALobbyStartGame::OnInteract(APlayerController* Player)
{
	if (HasAuthority())
	{
		USessionSubsystem* SessionSubsystem = GetGameInstance()->GetSubsystem<USessionSubsystem>();
		if (SessionSubsystem)
		{
			SessionSubsystem->StartGame();
		}
	}
}

