// Fill out your copyright notice in the Description page of Project Settings.


#include "MyCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AMyCharacter::AMyCharacter()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Input Mapping Context 「IMC_CharacterMove」を読み込む
	DefaultMappingContext = LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/Inputs/IMC_CharacterMove"));

	// Input Actionを読み込む
	ControlAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Inputs/Action/IA_Move"));
	JumpAction    = LoadObject<UInputAction>(nullptr, TEXT("/Game/Inputs/Action/IA_Jump"));
	LookAction    = LoadObject<UInputAction>(nullptr, TEXT("/Game/Inputs/Action/IA_Look"));

	// 変数の初期化
	IsFalling_ = false;
}

// Called when the game starts or when spawned
void AMyCharacter::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("MyCharacter BeginPlay Called!"));

	//Add Input Mapping Context
	if (const APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
	// ASeaPlaneの検索。FoundActorsに代入
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASeaPlane::StaticClass(), FoundActors);

	ConstraintComp->SetConstrainedComponents(
		CapsuleCollision, NAME_None,
		nullptr, NAME_None);
	// 回転（Angular）を全軸ロック
	ConstraintComp->SetAngularSwing1Limit(EAngularConstraintMotion::ACM_Locked, 0.f);
	ConstraintComp->SetAngularSwing2Limit(EAngularConstraintMotion::ACM_Locked, 0.f);
	ConstraintComp->SetAngularTwistLimit(EAngularConstraintMotion::ACM_Locked, 0.f);
	// 線形移動は自由（必要であれば以下も設定）
	ConstraintComp->SetLinearXLimit(ELinearConstraintMotion::LCM_Free, 0.f);
	ConstraintComp->SetLinearYLimit(ELinearConstraintMotion::LCM_Free, 0.f);
	ConstraintComp->SetLinearZLimit(ELinearConstraintMotion::LCM_Free, 0.f);
}

// Called every frame
void AMyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// ペイントする
	NearSeaPaint(50.0f);

	// ライントレースのために変数定義
	FVector nowLocationForLineTrace = GetActorLocation();																					// 現在の場所を取得
	//FRotator nowRotation = GetActorRotation();																							// 現在の回転を取得
	FHitResult HitActor;																													// ライントレースの関数用に作っただけ。レイに当たった物が入っている
	DeltaTime = GetWorld()->GetDeltaSeconds();														
	float InterpSpeed = 5.0f;																												// キャラのメッシュの回転をどれくらいなめらかにするか。数字が大きいほど早い
	const FVector IsFallingCheckLocation = FVector(nowLocationForLineTrace.X, nowLocationForLineTrace.Y, nowLocationForLineTrace.Z - 100);	// 地面にレイを飛ばし、ジャンプ可能か判断するためのもの。

	// 地面にレイを飛ばしてジャンプ中かどうかチェックする
	IsFalling_ = UKismetSystemLibrary::LineTraceSingle(GetWorld(), nowLocationForLineTrace, IsFallingCheckLocation, UEngineTypes::ConvertToTraceType(ECC_Visibility), false, TArray<AActor*> {this}, EDrawDebugTrace::ForOneFrame, HitActor, false, FColor::Green, FColor::Red, 0.f);

	// キャラクターが移動方向の向きを向く処理
	FVector Chara_Velocity = PawnMovement->GetVelocityForNavMovement();
	if (Chara_Velocity.Size() > 100.0f)
	{
		FRotator nowRotation = Chara_Velocity.ToOrientationRotator();
		FRotator targetRotation = FRotator(nowRotation.Pitch, nowRotation.Yaw - 90, nowRotation.Roll );
		FRotator newRotation = UKismetMathLibrary::RInterpTo(SK_Chara_Mesh->GetRelativeRotation(), targetRotation, DeltaTime, InterpSpeed);
		SK_Chara_Mesh->SetRelativeRotation(newRotation);
	}

	CharaMoveSpeed_ = Chara_Velocity.Size();
	FString Msg = FString::Printf(TEXT("Speed = %.2f"), CharaMoveSpeed_);
	GEngine->AddOnScreenDebugMessage(1, 0.f, FColor::Green, Msg);
}

// Called to bind functionality to input
void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// インプットアクションをバインドする
		EnhancedInputComponent->BindAction(ControlAction, ETriggerEvent::Triggered, this, &AMyCharacter::ControlPlayer);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AMyCharacter::Jump);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyCharacter::Look);
	}
}

void AMyCharacter::ControlPlayer(const FInputActionValue& Value)
{
	const FVector2D moveV = Value.Get<FVector2D>();

	// キャラクターの向きを取得し、移動方向とする
	FRotator pawnRotate = GetControlRotation();
	pawnRotate.Pitch = 0.f;
	pawnRotate.Roll = 0.f;
	FVector CharaVerticalDirection = UKismetMathLibrary::GetForwardVector(pawnRotate);
	FVector CharaSideDirection = UKismetMathLibrary::GetRightVector(pawnRotate);
	AddMovementInput(FVector(CharaVerticalDirection), moveV.Y);
	AddMovementInput(FVector(CharaSideDirection), moveV.X);
}

void AMyCharacter::Jump(const FInputActionValue& Value)
{
	// inputのValueをboolに変換
	if (const bool V = Value.Get<bool>() && IsFalling_)
	{
		CapsuleCollision->AddImpulse(FVector(0.0f, 0.0f, JumpImpulse_), TEXT("None"), true);
	}
}

void AMyCharacter::Look(const FInputActionValue& Value)
{
	FVector2D lookV = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		AddControllerYawInput(lookV.X);
		AddControllerPitchInput(lookV.Y);
		// Pawnが持っているControlの角度を取得する
		FRotator controlRotate = GetControlRotation();

		// PlayerControllerの角度を設定する
		UGameplayStatics::GetPlayerController(this, 0)->SetControlRotation(FRotator(controlRotate.Pitch, controlRotate.Yaw, 0.0f));
	}
}

bool AMyCharacter::GetIsFalling()
{
	return IsFalling_;
}

void AMyCharacter::NearSeaPaint(float circleRadius)
{
	FVector nowLocationForPaint = GetActorLocation();
	for (AActor* Actor : FoundActors)
	{
		// キャスト後、ロードする距離をスケールから計算
		ASeaPlane* SeaPlane = Cast<ASeaPlane>(Actor);
		FBox Box = SeaPlane->GetComponentsBoundingBox();
		float LoadDistance = Box.GetSize().Size() * 0.5f;

		// 必ずプレイヤーが塗れる範囲の海メッシュしか読み込まない
		if (SeaPlane && FVector::Dist(nowLocationForPaint, SeaPlane->GetActorLocation()) < LoadDistance)
		{
			SeaPlane->PaintCircle(nowLocationForPaint, circleRadius);
		}
	}
}