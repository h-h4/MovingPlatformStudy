// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RotationPlatform.generated.h"

UCLASS()
class MOVINGPLATFORMSTUDY_API ARotationPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	ARotationPlatform();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Rotate Settings")
	FRotator RotationVelocity = FRotator::ZeroRotator;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* Mesh;

	FTimerHandle VanishTimerHandle;

public:	
	virtual void Tick(float DeltaTime) override;
	
	void Rotate(float DeltaTime);

	void Vanish();

};
