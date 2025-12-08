// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Interfaces/CharacterBase.h"
#include "Components/TimelineComponent.h"
#include "Components/SplineComponent.h"
#include "RunCharacter.generated.h"

class AMapGenerator;

UCLASS()
class SEARUNNING_API ARunCharacter : public ACharacterBase
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ARunCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	/// <summary>
	/// 1F遅れて行われるBeginPlay()
	/// </summary>
	void DelayBeginPlay();

private:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void ControlPlayer(const FInputActionValue& Value);
	virtual void Jump(const FInputActionValue& Value);
	virtual void NearSeaPaint(float circleRadius);


	/// <summary>
	/// 道を選ぶアクション
	/// </summary>
	UPROPERTY(VisibleAnywhere, Category = "Input")
	TObjectPtr<UInputAction> WayChooseAction;

	/// <summary>
	/// 現在選んでいるスプライン
	/// </summary>
	UPROPERTY()
	TObjectPtr<USplineComponent> CurrentSpline;

	/// <summary>
	/// 道を選ぶアクション
	/// </summary>
	/// <param name="Value">入力アクション</param>
	UFUNCTION()
	void WayChoose(const FInputActionValue& Value);

	/// <summary>
	/// スプラインに沿った長さを示している
	/// </summary>
	UPROPERTY()
	float DistanceAlongSpline;

	/// <summary>
	/// 縦の移動速度
	/// </summary>
	UPROPERTY()
	float VerticalMoveSpeed = 2000;

	/// <summary>
	/// 横の移動速度
	/// </summary>
	UPROPERTY()
	float SideMoveSpeed;

	/// <summary>
	/// 横の移動速度の倍率
	/// </summary>
	UPROPERTY()
	float SideMovePower = 20;

	/// <summary>
	/// 左右移動できる限界値
	/// </summary>
	UPROPERTY()
	float LimitSideMove = 300;

	/// <summary>
	/// スプラインに沿って移動する処理
	/// </summary>
	UFUNCTION()
	void MoveAlongSpline();

	/// <summary>
	/// 今道を選べる状態か
	/// trueで選べる状態
	/// </summary>
	UPROPERTY()
	bool bCanWayChoose;

	/// <summary>
	/// 左の道を選んだらtrueになる
	/// 現在はカメラ回転のトリガーに使っている
	/// </summary>
	UPROPERTY()
	bool bChooseLeftWay;

	/// <summary>
	/// 右の道を選んだらtrueになる
	/// 現在はカメラ回転のトリガーに使っている
	/// </summary>
	UPROPERTY()
	bool bChooseRightWay;

	/// <summary>
	/// カメラの回転量(必ず90の公約数であること)
	/// </summary>
	UPROPERTY()
	float CameraRotationAmount = 18.0f;

	/// <summary>
	/// 現在カメラが回転できる状態か
	/// </summary>
	UPROPERTY()
	bool bCanRotateCamera;

	/// <summary>
	/// 道を選んだ際にカメラが回転する処理
	/// </summary>
	UFUNCTION()
	void SetCameraByWayChooce();

	/// <summary>
	/// 道選択でカメラが回転したとき、何度回転したか取る変数
	/// SetCameraByWayChoose()でしか使わない予定です！
	/// </summary>
	UPROPERTY()
	float TotalCameraRotate;

	/// <summary>
	/// タイムライン
	/// </summary>
	UPROPERTY()
	FTimeline JumpTimeline;

	/// <summary>
	/// ジャンプの高さを反映する変数
	/// </summary>
	UPROPERTY()
	float CurrentJumpOffset = 0.0f;

	/// <summary>
	/// タイムラインから呼ばれる関数
	/// カーブアセットを入れるとそこから自動で値を取ってくれる
	/// </summary>
	/// <param name="Value">カーブアセット</param>
	UFUNCTION()
	void OnJumpTimelineProgress(float Value);

	/// <summary>
	/// カーブアセット
	/// </summary>
	UPROPERTY(VisibleAnywhere)
	UCurveFloat* JumpCurve;

	/// <summary>
	/// マップをスポーン処理しているマップジェネレーター
	/// </summary>
	UPROPERTY()
	TObjectPtr<AMapGenerator> MapGenerator;

	/// <summary>
	/// アニメーションブループリント用関数
	/// 今ジャンプ中かどうかを返す
	/// </summary>
	/// <returns>trueで着地中</returns>
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "AllCharacter", meta = (AllowPrivateAccess = "true"))
	bool GetIsFalling();

	/// <summary>
	/// BPから呼び出して、道を選べるようにする関数
	/// </summary>
	UFUNCTION(BlueprintCallable, Category = "RunCharacter", meta = (AllowPrivateAccess = "true"))
	void SetCanWayChoose();

	/// <summary>
	/// BPから呼び出して、選ばれなかった道のマップを削除する関数
	/// </summary>
	UFUNCTION(BlueprintCallable, Category = "RunCharacter", meta = (AllowPrivateAccess = "true"))
	void DestroyNotChosenWay();

public:
	/// <summary>
	/// マップのセグメントを受け取る関数
	/// スポーン側で呼び出す
	/// </summary>
	/// <param name="actor">スポーンしたマップ</param>
	UFUNCTION()
	void SetMapSegment(AActor* actor);
};
