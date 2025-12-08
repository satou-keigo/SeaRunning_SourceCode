// Fill out your copyright notice in the Description page of Project Settings.


#include "Bomb.h"
#include "Components/PrimitiveComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ABomb::ABomb()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Cube = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	RootComponent = Cube;
	UStaticMesh* mesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Mesh/Bomb/Bomb1"));
	Cube->SetStaticMesh(mesh);
	Cube->SetCollisionProfileName(TEXT("OverlapAll"));

	// ”š’e‚Ì‘å‚«‚³•ÏX
	SetActorScale3D(FVector(11.f, 11.f, 11.f));

	// ”š’e‚ğæ‚Á‚½‚ÌŒø‰Ê‰¹‚ğİ’è
	SE_BombGet = LoadObject<USoundBase>(nullptr, TEXT("/Game/Sound/SE/BombGetSound"));
	this->score_ = -50;
}

// Called when the game starts or when spawned
void ABomb::BeginPlay()
{
	Super::BeginPlay();
	
	OnActorBeginOverlap.AddDynamic(this, &ABomb::CharacterBeginOverlap);
}

// Called every frame
void ABomb::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABomb::CharacterBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	if (OtherActor && (OtherActor != this))
	{
		USeaRunningGameInstance* MyGameInstance = Cast<USeaRunningGameInstance>(GetWorld()->GetGameInstance());
		MyGameInstance->score += score_;
		UGameplayStatics::PlaySound2D(this, SE_BombGet);
		Destroy();
	}
}