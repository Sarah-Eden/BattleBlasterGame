// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Tank.h"
#include "ScreenMessage.h"
#include "BattleBlasterGameMode.generated.h"

/**
 * 
 */
UCLASS()
class BATTLEBLASTER_API ABattleBlasterGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay();
	
public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<UScreenMessage> ScreenMessageClass;
	
	UScreenMessage* ScreenMessageWidget;
	
	ATank* Tank;
	int32 TowerCount;
	bool IsGameOver = false;
	bool IsVictory = false;
	
	UPROPERTY(EditAnywhere)
	float GameOverDelay = 3.0f;
	
	UPROPERTY(EditAnywhere)
	int32 CountdownDelay = 3;
	
	int32 CountdownSeconds;
	
	FTimerHandle CountdownTimerHandle;
	
	void ActorDied(AActor* DeadActor);
	void GameOverTimerTimeout();
	void OnCountdownTimerTimeout();
	
};
