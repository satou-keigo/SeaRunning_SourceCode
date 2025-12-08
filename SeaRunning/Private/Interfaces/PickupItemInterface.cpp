// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/PickupItemInterface.h"
#include "Kismet/KismetSystemLibrary.h"

// Add default functionality here for any IPickupItemInterface functions that are not pure virtual.

void IPickupItemInterface::CharacterBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	UKismetSystemLibrary::PrintString(NULL, TEXT("thisInterface"), true, true, FColor::Yellow, 0.1f, NAME_None);
}
