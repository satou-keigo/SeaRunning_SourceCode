// Fill out your copyright notice in the Description page of Project Settings.


#include "SeaPlane.h"
#include "MyCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "KismetProceduralMeshLibrary.h"
#include "Components/StaticMeshComponent.h"
#include "Rendering/ColorVertexBuffer.h"

// Sets default values
ASeaPlane::ASeaPlane()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PlaneMesh_ = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaneMeshComponent"));
	SeaMesh_ = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Enviro/Water/Maps/_GENERATED/sokor/SeaPlane"));
	PlaneMesh_->SetStaticMesh(SeaMesh_);
	PlaneMesh_->SetHiddenInGame(true);

	// プロシージャルコンポーネントの作成
	ProcMesh_ = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("ProcedualComponent"));
	RootComponent = ProcMesh_;

	SetActorRelativeScale3D(FVector(SetScaleValue, SetScaleValue, SetScaleValue));
}
	
void ASeaPlane::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// ProceduralMeshをクリア
	ProcMesh_->ClearAllMeshSections();

	if (PlaneMesh_ && SeaMesh_)
	{
		// ProceduralMeshにコピー
		UKismetProceduralMeshLibrary::CopyProceduralMeshFromStaticMeshComponent(DuplicateObject(PlaneMesh_, this), 0, ProcMesh_, true);

		// 頂点バッファを保存
		if (FProcMeshSection* MeshSection = ProcMesh_->GetProcMeshSection(0))
		{
			SavedVertices.Reset();
			CurrentColors.Reset();
			SavedNormals.Reset();
			SavedUVs.Reset();
			SavedTangents.Reset();

			for (const FProcMeshVertex& Vtx : MeshSection->ProcVertexBuffer)
			{
				SavedVertices.Add(Vtx.Position);
				CurrentColors.Add(Vtx.Color);
				SavedNormals.Add(Vtx.Normal);
				SavedUVs.Add(Vtx.UV0);
				SavedTangents.Add(Vtx.Tangent);
			}
		}
	}

}
// Called when the game starts or when spawned
void ASeaPlane::BeginPlay()
{
	Super::BeginPlay();

	// StaticMeshは要らないので消す(ここで消さないとコピーするときにバグります...もっといい所あるかも)
	PlaneMesh_->DestroyComponent();
}

// Called every frame
void ASeaPlane::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ASeaPlane::PaintCircle(FVector Center, float Radius)
{
	for (int32 i = 0; i < SavedVertices.Num(); i++)
	{
		// ローカルからワールド座標に変換して距離計算
		FVector WorldVertexPos = ProcMesh_->GetComponentTransform().TransformPosition(SavedVertices[i]);
		float ScaleFactor = ProcMesh_->GetComponentScale().X; // 10倍なら10
		float Dist = FVector::Dist(WorldVertexPos, Center) / ScaleFactor;

		if (Dist <= Radius)
		{
			// ペイント
			CurrentColors[i] = FColor(0, 0, 0, 255);
		}
	}

	ProcMesh_->UpdateMeshSection(
		0,
		SavedVertices,
		SavedNormals,     // BeginPlayで保存しておく
		SavedUVs,         // 同上
		CurrentColors,
		SavedTangents     // 同上
	);
}