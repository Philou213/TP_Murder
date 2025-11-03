// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/SkinSelector.h"
#include "TP_MurderCharacter.h"
#include "TP_MurderPlayerController.h"

// Sets default values
ASkinSelector::ASkinSelector()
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
	InteractionArea->OnComponentBeginOverlap.AddDynamic(this, &ASkinSelector::OnInteractionOverlapBegin);
	InteractionArea->OnComponentEndOverlap.AddDynamic(this, &ASkinSelector::OnInteractionOverlapEnd);


}

// Called when the game starts or when spawned
void ASkinSelector::BeginPlay()
{
	Super::BeginPlay();
	InteractionArea->SetSphereRadius(InteractionRange);
}

void ASkinSelector::OnInteractionOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ATP_MurderCharacter* Player = Cast<ATP_MurderCharacter>(OtherActor);
	if (Player)
	{
		Player->SetOverlappingInteractable(this);
	}
}


void ASkinSelector::OnInteractionOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ATP_MurderCharacter* Player = Cast<ATP_MurderCharacter>(OtherActor);
	if (Player)
	{
		Player->SetOverlappingInteractable(nullptr);
	}
}

void ASkinSelector::OnInteract(APlayerController* Player)
{
	if (HasAuthority())
	{
		if (ATP_Murder_PlayerState* PS = Player->GetPlayerState<ATP_Murder_PlayerState>())
		{
			FColor CurrentColor = PS->GetPlayerColor();

			// Find the index of the current color
			int32 CurrentIndex = AvailableColors.IndexOfByKey(CurrentColor);

			// If not found, default to -1
			if (CurrentIndex != INDEX_NONE)
			{
				// Move to next index, wrap around with modulus
				int32 NextIndex = (CurrentIndex + 1) % AvailableColors.Num();

				FColor NextColor = AvailableColors[NextIndex];

				// Apply the new color to the player
				PS->SetPlayerColor(NextColor);
			}
			else
			{
				// If the current color isn't in the list, just set to first
				PS->SetPlayerColor(AvailableColors[0]);
			}
		}
	}
}
