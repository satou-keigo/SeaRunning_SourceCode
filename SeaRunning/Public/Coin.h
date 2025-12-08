// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/PickupItemInterface.h"
#include "Components/StaticMeshComponent.h"
#include "SeaRunningGameInstance.h"
#include "Sound/SoundBase.h"
#include "Coin.generated.h"

UCLASS()
class SEARUNNING_API ACoin : public AActor, public IPickupItemInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACoin();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UFUNCTION()
	virtual void CharacterBeginOverlap(AActor* OverlappedActor, AActor* OtherActor) override;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> CoinMesh_;

	/// <summary>
	/// ƒRƒCƒ“‚ðŽæ‚Á‚½Žž‚É‚È‚éŒø‰Ê‰¹
	/// </summary>
	UPROPERTY()
	TObjectPtr<USoundBase> SE_CoinGet;
};
