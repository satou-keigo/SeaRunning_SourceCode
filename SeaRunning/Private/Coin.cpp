// Fill out your copyright notice in the Description page of Project Settings.


#include "Coin.h"
#include "Components/PrimitiveComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "RunCharacter.h"

// Sets default values
ACoin::ACoin()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CoinMesh_ = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	RootComponent = CoinMesh_;
	UStaticMesh* mesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Mesh/SM_Coin"));
	CoinMesh_->SetStaticMesh(mesh);
	CoinMesh_->SetCollisionProfileName(TEXT("OverlapAll"));

	// コインの大きさ変更
	SetActorScale3D(FVector(3.f, 3.f, 3.f));

	// 効果音の設定
	SE_CoinGet = LoadObject<USoundBase>(nullptr, TEXT("/Game/Sound/SE/CoinGetSound"));

	this->score_ = 100;
}

// Called when the game starts or when spawned
void ACoin::BeginPlay()
{
	Super::BeginPlay();

	OnActorBeginOverlap.AddDynamic(this, &ACoin::CharacterBeginOverlap);
}

// Called every frame
void ACoin::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// コインがくるくる回る処理
	FRotator nowRotation = GetActorRotation();
	FRotator newRotation = FRotator(nowRotation.Pitch, nowRotation.Yaw + 2, nowRotation.Roll);
	SetActorRotation(newRotation);
}

// キャラクターとオーバーラップしたらスコア計算。その後デストロイ
void ACoin::CharacterBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	UKismetSystemLibrary::PrintString(this, TEXT("CoinGet!!"), true, true, FColor::Cyan, 2.0f, NAME_None);
	if (OtherActor && (OtherActor == Cast<ARunCharacter>(OtherActor)))
	{
		USeaRunningGameInstance* MyGameInstance = Cast<USeaRunningGameInstance>(GetWorld()->GetGameInstance());
		MyGameInstance->score += score_;
		UGameplayStatics::PlaySound2D(this, SE_CoinGet);
		Destroy();		
	}
}