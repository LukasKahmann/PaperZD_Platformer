// Fill out your copyright notice in the Description page of Project Settings.


#include "BouncePad.h"

#include "ColorCharPaperZD.h"
#include "PaperFlipbookComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/PawnMovementComponent.h"


// Sets default values
ABouncePad::ABouncePad()
{
	PrimaryActorTick.bCanEverTick = true;
	
	DefaultSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultScene"));
	DefaultSceneComponent->SetupAttachment(RootComponent);
	
	FlipbookComponent = CreateDefaultSubobject<UPaperFlipbookComponent>(TEXT("Flipbook"));
	FlipbookComponent->SetupAttachment(DefaultSceneComponent);

	StaticMeshComponent =  CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComponent->SetupAttachment(DefaultSceneComponent);

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(DefaultSceneComponent);
	BoxCollision->SetCollisionProfileName("Trigger");
}

// Called when the game starts or when spawned
void ABouncePad::BeginPlay()
{
	Super::BeginPlay();
}

void ABouncePad::Bounce(AColorCharPaperZD* Character, FHitResult Hit)
{
	Character->OnBounce(Hit);
	// TODO PlayFlipbook
}

// Called every frame
void ABouncePad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

