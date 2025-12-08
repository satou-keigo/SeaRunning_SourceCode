// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PickupItemInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UPickupItemInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class SEARUNNING_API IPickupItemInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
protected:
	/// <summary>
	/// アイテムが持っているスコア
	/// </summary>
	int score_;			

	// キャラクターがオーバーラップした際の処理
	virtual void CharacterBeginOverlap(AActor* OverlappedActor, AActor* OtherActor) = 0;
};
