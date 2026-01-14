


#include "MovingPlatform.h"


AMovingPlatform::AMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Platform Mesh"));
    SetRootComponent(Mesh);

}


void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();

	GlobalStartLocation = GetActorLocation();
	GlobalTargetLocation = GetTransform().TransformPosition(TargetLocation);
}


void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Move(DeltaTime);
}


void AMovingPlatform::Move(float DeltaTime)
{
    if (FMath::IsNearlyZero(MoveSpeed) || GlobalStartLocation.Equals(GlobalTargetLocation)) return;

    FVector Direction = (GlobalTargetLocation - GlobalStartLocation).GetSafeNormal();

    FVector CurrentLocation = GetActorLocation();
    CurrentLocation += Direction * MoveSpeed * DeltaTime;

    float DistToTarget = FVector::Dist(GlobalStartLocation, GlobalTargetLocation);
    float DistMoved = FVector::Dist(GlobalStartLocation, CurrentLocation);

    if (DistMoved >= DistToTarget)
    {
        SetActorLocation(GlobalTargetLocation);

        FVector Temp = GlobalStartLocation;
        GlobalStartLocation = GlobalTargetLocation;
        GlobalTargetLocation = Temp;
    }
    else {
        SetActorLocation(CurrentLocation);
    }
}