// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameModeBase.h"
#include "RunCharacter.h"

AMyGameModeBase::AMyGameModeBase()
{
	DefaultPawnClass = ARunCharacter::StaticClass();
	GameStateClass = AMyGameStateBase::StaticClass();
}
