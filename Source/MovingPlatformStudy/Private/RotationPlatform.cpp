// Fill out your copyright notice in the Description page of Project Settings.


#include "RotationPlatform.h"

// Sets default values
ARotationPlatform::ARotationPlatform()
{
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Platform Mesh"));
	SetRootComponent(Mesh);

	PrimaryActorTick.bCanEverTick = true;
}

void ARotationPlatform::BeginPlay()
{
	Super::BeginPlay();
	
	GetWorld()->GetTimerManager().SetTimer(
		VanishTimerHandle,
		this,
		&ARotationPlatform::Vanish,
		5.0f,
		true
	);
}

void ARotationPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Rotate(DeltaTime);
}

void ARotationPlatform::Rotate(float DeltaTime) {
	if (RotationVelocity.IsNearlyZero(KINDA_SMALL_NUMBER)) { return; }
	AddActorLocalRotation(RotationVelocity * DeltaTime);
}

void ARotationPlatform::Vanish() {

    bool bCurrentlyHidden = IsHidden();
    bool bNewHiddenState = !bCurrentlyHidden;
    SetActorHiddenInGame(bNewHiddenState);
    SetActorEnableCollision(!bNewHiddenState);
}
