// Fill out your copyright notice in the Description page of Project Settings.


#include "BattleBlasterGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Tower.h"
#include "BattleBlasterGameInstance.h"

void ABattleBlasterGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	TArray<AActor*> Towers;
	
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATower::StaticClass(), Towers);
	TowerCount = Towers.Num();
	
	UE_LOG(LogTemp, Display, TEXT("Number of towers: %d"), TowerCount);
	
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (PlayerPawn)
	{
		Tank = Cast<ATank>(PlayerPawn);
	}
	
	int i = 0;
	while (i < Towers.Num())
	{
		AActor* TowerActor = Towers[i];
		if (TowerActor)
		{
			ATower* Tower = Cast<ATower>(TowerActor);
			if (Tower && Tank)
			{
				Tower->Tank = Tank;
				UE_LOG(LogTemp, Display, TEXT("%s setting the tank variable"), *Tower->GetActorNameOrLabel());
			}
		}
		i++;
	}
	
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(),0);
	if (PlayerController)
	{
		ScreenMessageWidget = CreateWidget<UScreenMessage>(PlayerController, ScreenMessageClass);
		if (ScreenMessageWidget)
		{
			ScreenMessageWidget->AddToPlayerScreen();
			ScreenMessageWidget->SetMessageText("Get Ready!");
		}
	}
	CountdownSeconds = CountdownDelay;
	GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &ABattleBlasterGameMode::OnCountdownTimerTimeout, 1.0f, true);
}


void ABattleBlasterGameMode::ActorDied(AActor* DeadActor)
{
	if (DeadActor == Tank)
	{
		// Tank died.
		Tank->HandleDestruction();
		IsGameOver = true;
	}
	else
	{
		// A Tower died.
		ATower* DeadTower = Cast<ATower>(DeadActor);
		if (DeadTower)
		{
			DeadTower->HandleDestruction();
			
			TowerCount--;
			if (TowerCount == 0)
			{
				UE_LOG(LogTemp, Display, TEXT("All towers destroyed. Victory!"));
				IsGameOver = true;
				IsVictory = true;
			}
		}
	}
	if (IsGameOver)
	{
		ScreenMessageWidget->SetVisibility(ESlateVisibility::Visible);
		FString GameOverString = IsVictory? "Victory!" : "Defeat!";
		
		FTimerHandle GameOverDelayTimer;
		GetWorldTimerManager().SetTimer(GameOverDelayTimer, this, &ABattleBlasterGameMode::GameOverTimerTimeout, GameOverDelay, false);
		
		ScreenMessageWidget->SetMessageText(GameOverString);
	}
}

void ABattleBlasterGameMode::GameOverTimerTimeout()
{
	UGameInstance* GameInstance = GetGameInstance();
	if (GameInstance)
	{
		UBattleBlasterGameInstance* BattleBlasterGameInstance = Cast<UBattleBlasterGameInstance>(GameInstance);
		if (BattleBlasterGameInstance)
		{
			if (IsVictory)
			{
				// Load next level
				BattleBlasterGameInstance->LoadNextLevel();
			}
			else
			{
				// Reload current level
				BattleBlasterGameInstance->RestartCurrentLevel();
			}
		}
	}
	
	
	
}

void ABattleBlasterGameMode::OnCountdownTimerTimeout()
{
	CountdownSeconds--;
	UE_LOG(LogTemp, Display, TEXT("Countdown: %d"), CountdownSeconds);
	
	if (CountdownSeconds > 0)
	{
		ScreenMessageWidget->SetMessageText(FString::FromInt(CountdownSeconds));
	}
	else if (CountdownSeconds == 0) 
	{
		ScreenMessageWidget->SetMessageText("Go!");
		Tank->SetPlayerEnabled(true);
	}
	else
	{
		GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
		ScreenMessageWidget->SetVisibility(ESlateVisibility::Hidden);
	}
}
