// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interfaces/CharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MyCharacter.generated.h"


UCLASS()
class SEARUNNING_API AMyCharacter : public ACharacterBase
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AMyCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void ControlPlayer(const FInputActionValue& Value);
	virtual void Jump(const FInputActionValue& Value);
	virtual void Look(const FInputActionValue& Value);
	virtual void NearSeaPaint(float circleRadius);



public:
	// アニメーションブループリント用関数
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "I madeFunction")
	bool GetIsFalling();
};
