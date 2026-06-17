#include "Actors/RotatingBuff.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ARotatingBuff::ARotatingBuff()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComponent = Super::CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = MeshComponent;
}

// Called when the game starts or when spawned
void ARotatingBuff::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ARotatingBuff::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const auto Angle = RotationSpeed * DeltaTime;
	const auto Rotation = FRotator{Angle, 0, 0};
	Super::AddActorLocalRotation(Rotation);
}
