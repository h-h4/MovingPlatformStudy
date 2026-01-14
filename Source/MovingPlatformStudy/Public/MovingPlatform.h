// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class MOVINGPLATFORMSTUDY_API AMovingPlatform : public AActor
{
	GENERATED_BODY()


public:	
	AMovingPlatform();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, meta = (MakeEditWidget = true), Category = "Move Settings")
	FVector TargetLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, Category = "Move Settings")
	float MoveSpeed = 0.f;

	FVector GlobalStartLocation = FVector::ZeroVector;
	FVector GlobalTargetLocation = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;

public:	
	virtual void Tick(float DeltaTime) override;

	void Move(float DeltaTime);
};
