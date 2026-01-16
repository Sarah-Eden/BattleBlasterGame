// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "Tank.h"
#include "Tower.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API ATower : public ABasePawn
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay();
	
public:
	virtual void Tick(float DeltaTime);
	ATank* Tank;
	
	UPROPERTY(EditAnywhere)
	float FireRange = 700.0f;
	
	UPROPERTY(EditAnywhere)
	float FireRate = 2.0f;
	
	void CheckFireCondition();
	
	bool IsInFireRange();
	
	void HandleDestruction();
};
