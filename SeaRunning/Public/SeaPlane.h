// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "ProceduralMeshComponent.h"
#include "SeaPlane.generated.h"

class UStaticMeshComponent;

UCLASS()
class SEARUNNING_API ASeaPlane : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASeaPlane();
	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	/// <summary>
	/// スタティックメッシュコンポーネント
	/// </summary>
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> PlaneMesh_;

	/// <summary>
	/// スタティックメッシュ
	/// </summary>
	UPROPERTY(VisibleAnywhere)
	UStaticMesh* SeaMesh_;

	/// <summary>
	/// プロシージャルメッシュコンポーネント
	/// </summary>
	UPROPERTY(VisibleAnywhere)
	UProceduralMeshComponent* ProcMesh_;

	TArray<FVector> SavedVertices;
	TArray<FColor> CurrentColors;
	TArray<FVector> SavedNormals;
	TArray<FVector2D> SavedUVs;
	TArray<FProcMeshTangent> SavedTangents;

private:
	/// <summary>
	/// SeaPlaneの大きさをここで設定
	/// </summary>
	const float SetScaleValue = 10.0f;

public:

	UFUNCTION()
	void PaintCircle(FVector Center, float Radius);
};
