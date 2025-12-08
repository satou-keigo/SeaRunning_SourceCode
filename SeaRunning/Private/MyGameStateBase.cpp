// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameStateBase.h"
#include "SeaRunningGameInstance.h"

void AMyGameStateBase::BeginPlay()
{
	Super::BeginPlay();

	// スコアのリセット
	USeaRunningGameInstance* GameInstance = Cast<USeaRunningGameInstance>(GetGameInstance());
	if (GameInstance)
	{
		GameInstance->score = 0;
	}
}