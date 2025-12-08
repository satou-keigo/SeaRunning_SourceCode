// Fill out your copyright notice in the Description page of Project Settings.


#include "RunCharacter.h"
#include "MapGenerator.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ARunCharacter::ARunCharacter() :
	bCanWayChoose(false),
	bChooseLeftWay(false),
	bChooseRightWay(false),
	bCanRotateCamera(false)
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// ジャンプのカーブを読み込む
	JumpCurve = LoadObject<UCurveFloat>(nullptr, TEXT("/Game/Math/JumpCurveBase"));

	// Input Mapping Context 「IMC_CharacterMove」を読み込む
	DefaultMappingContext = LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/Inputs/IMC_CharacterMove"));

	// Input Actionを読み込む
	ControlAction   = LoadObject<UInputAction>(nullptr, TEXT("/Game/Inputs/Action/IA_Move"));
	JumpAction      = LoadObject<UInputAction>(nullptr, TEXT("/Game/Inputs/Action/IA_Jump"));
	WayChooseAction = LoadObject<UInputAction>(nullptr, TEXT("/Game/Inputs/Action/IA_WayChoose"));

	// 変数の初期化
	IsFalling_ = true;

	// キャラクターの回転をYaw以外ロックする
	CapsuleCollision->BodyInstance.bLockXRotation = true;
	CapsuleCollision->BodyInstance.bLockYRotation = true;
	CapsuleCollision->BodyInstance.bLockZRotation = false;
}

// Called when the game starts or when spawned
void ARunCharacter::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimerForNextTick(this, &ARunCharacter::DelayBeginPlay);

	//Add Input Mapping Context
	if (const APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	if (JumpCurve)
	{
		FOnTimelineFloat ProgressFunction;
		ProgressFunction.BindUFunction(this, FName("OnJumpTimelineProgress"));
		JumpTimeline.AddInterpFloat(JumpCurve, ProgressFunction);
		JumpTimeline.SetLooping(false);
	}

	// キャスト
	MapGenerator = Cast<AMapGenerator>(UGameplayStatics::GetActorOfClass(GetWorld(), AMapGenerator::StaticClass()));
}

void ARunCharacter::DelayBeginPlay()
{
	// マップがスポーンしていない状態だと読み込めないので、1F遅らせている
	if (FoundActors.IsEmpty()) return;
	CurrentSpline = MapGenerator->GetMapSpline("Forward");
}

// Called every frame
void ARunCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// マップがない状態で処理するのは危険なので、絶対に処理しない
	if (FoundActors.IsEmpty())
	{
		UE_LOG(LogTemp, Error, TEXT("Map is Not Found!"));
		return;
	}

	// ペイントする
	NearSeaPaint(PaintDistance_);

	// タイムライン更新
	JumpTimeline.TickTimeline(DeltaTime);

	// スプライン処理
	MoveAlongSpline();

	// カメラ回転処理（boolは選んだ時と関数内で管理）
	SetCameraByWayChooce();

	//こいつら後でヘッダーに書く。あとHitActorを関数内で宣言できないか？
	// ライントレースの関数用に作っただけ。レイに当たった物が入っている
	FHitResult HitActor;

	// 地面にレイを飛ばしてジャンプ中かどうかチェックする
	IsFalling_ = UKismetSystemLibrary::LineTraceSingle(
		GetWorld(), 
		GetActorLocation(), 
		FVector(GetActorLocation().X,GetActorLocation().Y, GetActorLocation().Z - 100),
		UEngineTypes::ConvertToTraceType(ECC_Visibility),
		false, TArray<AActor*> {this}, 
		EDrawDebugTrace::ForOneFrame, 
		HitActor,
		false,
		FColor::Green, 
		FColor::Red, 
		0.f);
}

// Called to bind functionality to input
void ARunCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// インプットアクションをバインドする
		EnhancedInputComponent->BindAction(ControlAction,   ETriggerEvent::Triggered, this, &ARunCharacter::ControlPlayer);
		EnhancedInputComponent->BindAction(JumpAction,      ETriggerEvent::Triggered, this, &ARunCharacter::Jump);
		EnhancedInputComponent->BindAction(WayChooseAction, ETriggerEvent::Triggered, this, &ARunCharacter::WayChoose);
	}
}

void ARunCharacter::ControlPlayer(const FInputActionValue& Value)
{
	const FVector2D moveV = Value.Get<FVector2D>();
	
	// 左右に行ける限界値を超えようとしたら処理を止めて行かせない
	if (SideMoveSpeed <= -LimitSideMove && moveV.X < 0) return;
	if (SideMoveSpeed >=  LimitSideMove && moveV.X > 0) return;
	SideMoveSpeed += moveV.X * SideMovePower;
}

void ARunCharacter::Jump(const FInputActionValue& Value)
{
	if (IsFalling_)
	{
		if (JumpTimeline.IsPlaying()) return;
		JumpTimeline.PlayFromStart();
	}
}

void ARunCharacter::WayChoose(const FInputActionValue& Value)
{
	FVector2D MouseClick = Value.Get<FVector2D>();

	if (bCanWayChoose == false) return;

	// 選択する前に初期化
	bChooseLeftWay = false;
	bChooseRightWay = false;

	if (MouseClick.X == 1.0f)
	{
		CurrentSpline = MapGenerator->GetMapSpline("Left");

		MapGenerator->SpawnNextPair(FoundActors[FoundActors.Num() - 2]);
		
		// スプラインに対する距離をリセットする
		DistanceAlongSpline = 0;

		// 選んだあとは選べない状態に戻す
		bCanWayChoose = false;
		// 左を選択したため左をtrueにする
		bChooseLeftWay = true;
		bCanRotateCamera = true;
	}
	
	if (MouseClick.X == -1.0f)
	{
		CurrentSpline = MapGenerator->GetMapSpline("Right");

		MapGenerator->SpawnNextPair(FoundActors[FoundActors.Num() - 1]);

		// スプラインに対する距離をリセットする
		DistanceAlongSpline = 0;
		// 選んだあとは選べない状態に戻す
		bCanWayChoose = false;
		// 右を選択したため右をtrueにする
		bChooseRightWay = true;
		bCanRotateCamera = true;
	}
}

void ARunCharacter::MoveAlongSpline()
{
	if (CurrentSpline)
	{
		DistanceAlongSpline += VerticalMoveSpeed * GetWorld()->GetDeltaSeconds();
		FVector SplineLocation = CurrentSpline->GetLocationAtDistanceAlongSpline(DistanceAlongSpline, ESplineCoordinateSpace::World);
		FVector Forward = CurrentSpline->GetDirectionAtDistanceAlongSpline(DistanceAlongSpline, ESplineCoordinateSpace::World);
		FVector Right = FVector::CrossProduct(FVector::UpVector, Forward).GetSafeNormal();

		FVector Offset = Right * SideMoveSpeed;
		Offset.Z = CurrentJumpOffset;
		FVector FinalLocation = SplineLocation + Offset;

		SetActorLocation(FinalLocation);

		FRotator SplineRotate = CurrentSpline->GetRotationAtDistanceAlongSpline(DistanceAlongSpline, ESplineCoordinateSpace::World);
		FRotator newRotation = FRotator(SplineRotate.Pitch, GetActorRotation().Yaw, SplineRotate.Roll);
		SetActorRotation(newRotation);
	}
}

bool ARunCharacter::GetIsFalling()
{
	return IsFalling_;
}

void ARunCharacter::NearSeaPaint(float circleRadius)
{
	FVector nowLocationForPaint = GetActorLocation();
	for (AActor* Actor : FoundActors)
	{
		ASeaPlane* SeaPlane = MapGenerator->GetSeaPlaneByMap(Actor);
		if (!SeaPlane) {
			UE_LOG(LogTemp, Warning, TEXT("SeaPlane is NULL"));
			continue;
		}
		FBox Box = Actor->GetComponentsBoundingBox();
		float LoadDistance = Box.GetSize().Size() * 0.5f;

		// 必ずプレイヤーが塗れる範囲の海メッシュしか読み込まない
		if (FVector::Dist(nowLocationForPaint, SeaPlane->GetActorLocation()) < LoadDistance)
		{
			SeaPlane->PaintCircle(nowLocationForPaint, circleRadius);
		}
	}
}

void ARunCharacter::OnJumpTimelineProgress(float Value)
{
	// カーブの値をそのまま高さに使う
	CurrentJumpOffset = Value;
}

void ARunCharacter::SetMapSegment(AActor* actor)
{
	FoundActors.Add(actor);
}

void ARunCharacter::SetCanWayChoose()
{
	bCanWayChoose = true;
}

void ARunCharacter::DestroyNotChosenWay()
{
	if (bChooseLeftWay)
	{
		// 選ばれなかったマップと走ってたマップは削除
		FoundActors[FoundActors.Num() - 3]->Destroy();
		FoundActors[FoundActors.Num() - 5]->Destroy();
		FoundActors.RemoveAll([](AActor* RemoveActor) {return !IsValid(RemoveActor); });
	}
	if (bChooseRightWay)
	{
		// 選ばれなかったマップと走ってたマップは削除
		FoundActors[FoundActors.Num() - 4]->Destroy();
		FoundActors[FoundActors.Num() - 5]->Destroy();
		FoundActors.RemoveAll([](AActor* RemoveActor) {return !IsValid(RemoveActor); });
	}
}

void ARunCharacter::SetCameraByWayChooce()
{
	if (bCanRotateCamera == false) return;

	// 現在の回転を取っておく
	FRotator nowRotation = GetActorRotation();

	// 左を選んだ場合
	if (bChooseLeftWay)
	{
		nowRotation.Yaw -= CameraRotationAmount;
		SetActorRotation(nowRotation);

		TotalCameraRotate -= CameraRotationAmount;
		// 90度回転したら処理を終える
		if (TotalCameraRotate == -90.f)
		{
			bCanRotateCamera = false;
			TotalCameraRotate = 0;
		}
	}

	// 右を選んだ場合
	if (bChooseRightWay)
	{
		nowRotation.Yaw += CameraRotationAmount;
		SetActorRotation(nowRotation);

		TotalCameraRotate += CameraRotationAmount;
		// 90度回転したら処理を終える
		if (TotalCameraRotate == 90)
		{
			bCanRotateCamera = false;
			TotalCameraRotate = 0;
		}
	}
}