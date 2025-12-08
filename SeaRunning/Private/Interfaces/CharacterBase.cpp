// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/CharacterBase.h"

// Sets default values
ACharacterBase::ACharacterBase()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// 1.SkeletalMeshComponentの追加、2.スケルタルメッシュの取得、3.それをコンポーネントに設定、4.5.位置と回転の調整
	SK_Chara_Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	USkeletalMesh* SKMesh = LoadObject<USkeletalMesh>(nullptr, TEXT("/Game/Sci-FI_Troopers_Collection/SciFITrooper-01/SkeletalMesh/SK_SciFITrooper-01"));
	SK_Chara_Mesh->SetSkeletalMesh(SKMesh);
	SK_Chara_Mesh->SetRelativeLocation(FVector(0.f, 0.f, -96.f));
	SK_Chara_Mesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

	// スケルタルメッシュに物理アセットとアニメーションクラスの設定
	UPhysicsAsset* Phy_SK_Asset = LoadObject<UPhysicsAsset>(nullptr, TEXT("/Game/Sci-FI_Troopers_Collection/SciFITrooper-01/SkeletalMesh/PA_SciFITrooper-01_PhysicsAsset"));
	SK_Chara_Mesh->PhysicsAssetOverride = Phy_SK_Asset;

	// SpringArmを追加し、長さを設定。アクタに合わせて回転もする
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArm->TargetArmLength = 800.0f;
	SpringArm->SetRelativeRotation(FRotator(-30.f, 0.f, 0.f));
	//SpringArm->bUsePawnControlRotation = true;

	// CameraのLagを有効にする
	SpringArm->bEnableCameraLag = true;

	// Cameraを追加する
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));

	// Capsuleを追加し、サイズを設定
	CapsuleCollision = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
	CapsuleCollision->InitCapsuleSize(42.0f, 96.0f);

	// カプセルコリジョンの物理挙動をオンにし、衝突判定をポーンにする
	CapsuleCollision->SetSimulatePhysics(true);
	CapsuleCollision->SetCollisionProfileName(TEXT("Pawn"));

	//CapsuleCollision->SetConstraintMode
	ConstraintComp = CreateDefaultSubobject<UPhysicsConstraintComponent>(TEXT("Constraint"));
	ConstraintComp->SetupAttachment(RootComponent);

	// FoatingPawnMovementの追加
	PawnMovement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("PawnMovement"));

	// コンポーネントのアタッチ(階層も表してるよ)
	RootComponent = CapsuleCollision;
	SK_Chara_Mesh->SetupAttachment(RootComponent);
	SpringArm->SetupAttachment(RootComponent);
	Camera->SetupAttachment(SpringArm);
}

// Called when the game starts or when spawned
void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();

	// NoBound物理マテリアルを適用する。
	UPhysicalMaterial* NoBound = LoadObject<UPhysicalMaterial>(nullptr, TEXT("/Game/Materials/PM_NoBound"));
	CapsuleCollision->SetPhysMaterialOverride(NoBound);

	
	UClass* AnimBPClass = StaticLoadClass(UAnimInstance::StaticClass(), nullptr, TEXT("/Game/Sci-FI_Troopers_Collection/SciFITrooper-01/Blueprints/ABP_SciFITrooper-01.ABP_SciFITrooper-01_C"));
	if (IsValid(AnimBPClass))
	{
		SK_Chara_Mesh->SetAnimInstanceClass(AnimBPClass);
	}
}

// Called every frame
void ACharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ACharacterBase::ControlPlayer(const FInputActionValue& Value)
{
}

void ACharacterBase::Jump(const FInputActionValue& Value)
{
}

void ACharacterBase::Look(const FInputActionValue& Value)
{
}

void ACharacterBase::NearSeaPaint(float circleRadius)
{
}