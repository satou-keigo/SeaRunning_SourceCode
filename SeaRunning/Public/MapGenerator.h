// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "SeaPlane.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/ArrowComponent.h"
#include "Components/SplineComponent.h"
#include "MapGenerator.generated.h"

UCLASS()
class SEARUNNING_API AMapGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMapGenerator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	/// <summary>
	/// 最初だけ生成される前向きのセグメント
	/// </summary>
	UPROPERTY()
	AActor* ForwardMap;

	/// <summary>
	/// 左に生成されるマップ
	/// </summary>
	UPROPERTY()
	AActor* LeftMap;

	/// <summary>
	/// 右に生成されるマップ
	/// </summary>
	UPROPERTY()
	AActor* RightMap;

	/// <summary>
	/// 海マップのセグメントを格納する変数
	/// </summary>
	UPROPERTY()
	TSubclassOf<AActor> SeaMapSegmentBPClass;

	/// <summary>
	/// 生成した海マップのセグメントが入っている
	/// 最初はForward、その後はLeft,Right,Left,Right...と入っていく
	/// </summary>
	UPROPERTY()
	TArray<AActor*> SpawnedSegments;

	/// <summary>
	/// 最初だけ生成するマップ
	/// 前向きのを一つとそこから左右に一個ずつ。計三個生成する。
	/// </summary>
	UFUNCTION()
	void SpawnInitialSegments();

	/// <summary>
	/// アクターにあるArrowComponentを探す関数
	/// </summary>
	/// <param name="Target">探索対象のアクター</param>
	/// <param name="ArrowName">取得したいArrowComponentの名前</param>
	/// <returns>名前が一致したArrowComponent</returns>
	UFUNCTION()
	UArrowComponent* FindArrowByName(AActor* Target, const FName& ArrowName) const;

public:

	/// <summary>
	/// 次のマップをスポーンする関数
	/// </summary>
	/// <param name="SelectedMap">左右どちらか選んだマップ</param>
	UFUNCTION()
	void SpawnNextPair(AActor* SelectedMap);

	/// <summary>
	/// スプラインを取得する関数
	/// Forward,Left,Rightいずれか欲しい名前を引数に入れる
	/// </summary>
	/// <param name="NeedDirection">取得したい向き</param>
	/// <returns>対応した向きのスプライン</returns>
	UFUNCTION()
	USplineComponent* GetMapSpline(const FName& NeedDirection) const;


	/// <summary>
	/// SeaPlaneをマップセグメントから取得する関数
	/// </summary>
	/// <param name="actor">マップのセグメント</param>
	/// <returns>ChildActorComponentのSeaPlane</returns>
	UFUNCTION()
	ASeaPlane* GetSeaPlaneByMap(AActor* actor);
};
