// Fill out your copyright notice in the Description page of Project Settings.


#include "MapGenerator.h"
#include "RunCharacter.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
AMapGenerator::AMapGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Blueprintクラス読み込み
	static ConstructorHelpers::FClassFinder<AActor> RoadBP(TEXT("/Game/Maps/MapSegments/Map1"));
	if (RoadBP.Succeeded())
	{
		SeaMapSegmentBPClass = RoadBP.Class;
		UE_LOG(LogTemp, Log, TEXT("BP_RoadSegment successfully loaded."));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load BP_RoadSegment! Check the path."));
	}
}

// Called when the game starts or when spawned
void AMapGenerator::BeginPlay()
{
	Super::BeginPlay();
	
	if (!SeaMapSegmentBPClass)
	{
		UE_LOG(LogTemp, Error, TEXT("SeaMapSegmentBPClass is null."));
		return;
	}

	SpawnInitialSegments();
}

// Called every frame
void AMapGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMapGenerator::SpawnInitialSegments()
{
	// 最初の前向きのマップ
	ForwardMap = GetWorld()->SpawnActor<AActor>(SeaMapSegmentBPClass, GetActorLocation(), GetActorRotation());

	// 最初の左右ペア
	LeftMap = ForwardMap;
	RightMap = ForwardMap;

	if (!ForwardMap)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to spawn initial segments."));
		return;
	}

	SpawnedSegments.Add(ForwardMap);

	ARunCharacter* hoge = Cast<ARunCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (!hoge) return;
	hoge->SetMapSegment(ForwardMap);


	SpawnNextPair(ForwardMap);
}

void AMapGenerator::SpawnNextPair(AActor* SelectedMap)
{
	if (!SelectedMap || !SeaMapSegmentBPClass) return;

	// 要らない配列があったら消して整理する
	SpawnedSegments.RemoveAll([](AActor* RemoveActor) {return !IsValid(RemoveActor); });

	// スポーン場所であるArrowComponentを取得
	UArrowComponent* LeftAttach = FindArrowByName(SelectedMap, TEXT("LeftSpawnPoint"));
	UArrowComponent* RightAttach = FindArrowByName(SelectedMap, TEXT("RightSpawnPoint"));

	if (!LeftAttach || !RightAttach)
	{
		UE_LOG(LogTemp, Warning, TEXT("Nou Found Left or Right AttachPoint."));
		return;
	}

	// 左側の次
	AActor* NewLeft = GetWorld()->SpawnActor<AActor>(
		SeaMapSegmentBPClass,
		LeftAttach->GetComponentLocation(),
		LeftAttach->GetComponentRotation());

	// 右側の次
	AActor* NewRight = GetWorld()->SpawnActor<AActor>(
		SeaMapSegmentBPClass,
		RightAttach->GetComponentLocation(),
		RightAttach->GetComponentRotation());

	// 配列にスポーンしたマップを追加
	if (!NewLeft && !NewRight) return;
	SpawnedSegments.Add(NewLeft);
	SpawnedSegments.Add(NewRight);

	// プレイヤーにも同じマップを配列に渡す
	ARunCharacter* hoge = Cast<ARunCharacter>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	if (!hoge) return;
	hoge->SetMapSegment(NewLeft);
	hoge->SetMapSegment(NewRight);

}

UArrowComponent* AMapGenerator::FindArrowByName(AActor* Target, const FName& ArrowName) const
{
	if (!Target) return nullptr;

	TArray<UArrowComponent*> Arrows;
	Target->GetComponents<UArrowComponent>(Arrows);

	// 名前が一致するアローコンポーネントを見つけるまで探す
	for (UArrowComponent* Arrow : Arrows)
	{
		if (Arrow && Arrow->GetName() == ArrowName.ToString())
		{
			return Arrow;
		}
	}

	return nullptr;
}

USplineComponent* AMapGenerator::GetMapSpline(const FName& NeedDirection) const
{
	// "Forward"が引数で渡された場合
	if (NeedDirection.ToString() == "Forward")
	{
		if (ForwardMap == nullptr)
		{
			UE_LOG(LogTemp, Error, TEXT("ForwardMap is NULL."));
			return nullptr;
		}
		TObjectPtr<UActorComponent> ForwardActor;
		ForwardActor = ForwardMap->GetComponentByClass(USplineComponent::StaticClass());
		TObjectPtr<USplineComponent> ForwardSpline = Cast<USplineComponent>(ForwardActor);
		return ForwardSpline;
	}

	// "Left"が引数で渡された場合
	else if (NeedDirection.ToString() == "Left")
	{
		TObjectPtr<UActorComponent> LeftActor;
		LeftActor = SpawnedSegments[SpawnedSegments.Num() - 2]->GetComponentByClass(USplineComponent::StaticClass());
		TObjectPtr<USplineComponent> LeftSpline = Cast<USplineComponent>(LeftActor);
		return LeftSpline;
	}

	// "Right"が引数で渡された場合
	else if (NeedDirection.ToString() == "Right")
	{
		TObjectPtr<UActorComponent> RightActor;
		RightActor = SpawnedSegments[SpawnedSegments.Num() - 1]->GetComponentByClass(USplineComponent::StaticClass());
		TObjectPtr<USplineComponent> RightSpline = Cast<USplineComponent>(RightActor);
		return RightSpline;
	}
	
	// Forward,Left,Right以外の文字列が引数で渡された場合
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Not Found NeedDirection."))
		return nullptr;
	}
}

ASeaPlane* AMapGenerator::GetSeaPlaneByMap(AActor* actor)
{
	TArray<TObjectPtr<UActorComponent>> ActorArray;
	ActorArray = actor->K2_GetComponentsByClass(UChildActorComponent::StaticClass());

	// "SeaPlane"という名前の子アクターコンポーネントが見つかるまで捜索
	for (UActorComponent* TakeActor : ActorArray)
	{
		UChildActorComponent* ChildCom = Cast<UChildActorComponent>(TakeActor);
		if (ChildCom && ChildCom->GetName() == "SeaPlane")
		{
			ASeaPlane* SeaPlane = Cast<ASeaPlane>(ChildCom->GetChildActor());
			return SeaPlane;
		}
	}

	return nullptr;
}