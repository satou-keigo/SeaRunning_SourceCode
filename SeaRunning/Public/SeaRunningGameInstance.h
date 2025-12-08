// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "SeaRunningGameInstance.generated.h"

/**
 * ÉXÉRÉAä«óù
 */
UCLASS()
class SEARUNNING_API USeaRunningGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadOnly)
	int score;
};
