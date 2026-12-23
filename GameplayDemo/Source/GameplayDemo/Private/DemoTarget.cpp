#include "DemoTarget.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ADemoTarget::ADemoTarget()
{
	PrimaryActorTick.bCanEverTick = false;
	TargetMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TargetMesh"));
	RootComponent = TargetMesh;
	TargetMesh->SetCollisionProfileName(TEXT("BlockAll"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded())
	{
		TargetMesh->SetStaticMesh(Cube.Object);
	}
}

float ADemoTarget::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	const float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (AppliedDamage > 0.0f)
	{
		Health -= AppliedDamage;
		if (Health <= 0.0f)
		{
			Destroy();
		}
	}
	return AppliedDamage;
}
