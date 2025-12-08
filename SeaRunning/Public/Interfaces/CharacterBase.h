// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "SeaPlane.h"
#include "PhysicsEngine/PhysicsAsset.h"
#include "PhysicsEngine/PhysicsConstraintComponent.h"
#include "CharacterBase.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UCapsuleComponent;
class UInputMappingContext;
class UInputAction;
class UFloatingPawnMovement;

UCLASS()
class ACharacterBase : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACharacterBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	///////////////////////////////////////////
	//変数
	///////////////////////////////////////////

	/// <summary>
	/// 移動速度
	/// </summary>
	UPROPERTY()
	float CharaMoveSpeed_;

	/// <summary>
	/// ジャンプ力（キャラクターの下に出す衝撃波の力）
	/// </summary>
	UPROPERTY(BluePrintReadOnly)
	float JumpImpulse_ = 200.f;

	/// <summary>
	/// ペイントする距離（定義の部分でだけ変更すること）
	/// </summary>
	UPROPERTY()
	float PaintDistance_ = 50.0f;

	/// <summary>
	/// 現在ジャンプ可能か管理する
	/// trueで着地している（ジャンプ可能）
	/// </summary>
	UPROPERTY()
	bool IsFalling_;

	/// <summary>
	/// 海のメッシュ格納用配列
	/// </summary>
	UPROPERTY()
	TArray<AActor*> FoundActors;

	///////////////////////////////////////////
	//関数
	///////////////////////////////////////////

	/// <summary>
	/// 移動処理
	/// </summary>
	/// <param name="Value">入力アクション</param>
	UFUNCTION()
	virtual void ControlPlayer(const FInputActionValue& Value);

	/// <summary>
	/// ジャンプ処理
	/// </summary>
	/// <param name="Value">入力アクション</param>[
	UFUNCTION()
	virtual void Jump(const FInputActionValue& Value);

	/// <summary>
	/// カメラ処理
	/// </summary>
	/// <param name="Value">入力アクション</param>
	UFUNCTION()
	virtual void Look(const FInputActionValue& Value);

	/// <summary>
	/// 近くの海メッシュの頂点を塗る関数
	/// </summary>
	/// <param name="circleRadius">円の半径</param>
	UFUNCTION()
	virtual void NearSeaPaint(float circleRadius);

	///////////////////////////////////////////
	//コンポーネント
	///////////////////////////////////////////

	/// <summary>
	/// コントローラー
	/// </summary>
	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	/// <summary>
	/// 移動アクション
	/// </summary>
	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> ControlAction;

	/// <summary>
	/// ジャンプアクション
	/// </summary>
	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> JumpAction;

	/// <summary>
	/// カメラアクション
	/// </summary>
	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LookAction;

	/// <summary>
	/// スケルタルメッシュコンポーネント
	/// </summary>
	UPROPERTY(VisibleInstanceOnly)
	TObjectPtr<USkeletalMeshComponent> SK_Chara_Mesh;

	/// <summary>
	/// スプリングアームコンポーネント
	/// </summary>
	UPROPERTY(VisibleAnywhere, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> SpringArm;

	/// <summary>
	/// カメラコンポーネント
	/// </summary>
	UPROPERTY(VisibleAnywhere, Category = Camera, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> Camera;

	/// <summary>
	/// カプセルコリジョンコンポーネント
	/// </summary>
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCapsuleComponent> CapsuleCollision;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPhysicsConstraintComponent> ConstraintComp;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UFloatingPawnMovement> PawnMovement;
};
