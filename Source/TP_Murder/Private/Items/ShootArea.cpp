// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/ShootArea.h"

#include "TP_MurderCharacter.h"
#include "Core/TP_Murder_PlayerState.h"

// Sets default values
AShootArea::AShootArea()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Root
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// Trigger box
	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetupAttachment(RootComponent);
	TriggerBox->SetBoxExtent(FVector(100.f));
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionObjectType(ECC_WorldDynamic);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	TriggerBox->SetGenerateOverlapEvents(true);

	// Visible mesh
	VisibleBox = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisibleBox"));
	VisibleBox->SetupAttachment(RootComponent);
	VisibleBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Text3D = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Text3D"));
	Text3D->SetupAttachment(VisibleBox);

	Text3D->SetText(FText::FromString(TEXT("Unlock one bullet (Innocent only)")));
	Text3D->SetHorizontalAlignment(EHTA_Center);
	Text3D->SetVerticalAlignment(EVRTA_TextCenter);
	Text3D->SetWorldSize(20.f);
	Text3D->SetTextRenderColor(FColor::White);

	Text3D->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	
}

// Called when the game starts or when spawned
void AShootArea::BeginPlay()
{
	Super::BeginPlay();

	TriggerBox->OnComponentBeginOverlap.AddDynamic(
	this,
	&AShootArea::OnTriggerBegin
);
}

void AShootArea::OnTriggerBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ATP_MurderCharacter* Character = Cast<ATP_MurderCharacter>(OtherActor))
	{
		ATP_Murder_PlayerState* Murder_PlayerState = Cast<ATP_Murder_PlayerState>(Character->GetPlayerState());
		if (Murder_PlayerState && Murder_PlayerState->GetPlayerRole() != EPlayerRole::Innocent) return;
		Character->TryActiveOneTimeShot();
		Destroy();
	}
}


