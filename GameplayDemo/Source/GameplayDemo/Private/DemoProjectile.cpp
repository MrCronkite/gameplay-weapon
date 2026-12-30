#include "DemoProjectile.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"

ADemoProjectile::ADemoProjectile()
{
    PrimaryActorTick.bCanEverTick = false;
    InitialLifeSpan = 3.0f;

    Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
    SetRootComponent(Collision);
    Collision->InitSphereRadius(2.0f);
    Collision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Collision->SetCollisionObjectType(ECC_WorldDynamic);
    Collision->SetCollisionResponseToAllChannels(ECR_Block);
    Collision->SetNotifyRigidBodyCollision(true);
    Collision->BodyInstance.bUseCCD = true;
    Collision->OnComponentHit.AddDynamic(this, &ADemoProjectile::HandleHit);

    Visual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Visual"));
    Visual->SetupAttachment(Collision);
    Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->UpdatedComponent = Collision;
    ProjectileMovement->InitialSpeed = 20000.0f;
    ProjectileMovement->MaxSpeed = 20000.0f;
    ProjectileMovement->ProjectileGravityScale = 0.0f;
    ProjectileMovement->bRotationFollowsVelocity = true;
}

void ADemoProjectile::ConfigureShot(float InDamage, AActor* Shooter)
{
    Damage = InDamage;
    if (IsValid(Shooter))
    {
        Collision->IgnoreActorWhenMoving(Shooter, true);
    }
}

void ADemoProjectile::HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit)
{
    if (!IsValid(OtherActor) || OtherActor == GetInstigator() || OtherActor == this)
    {
        return;
    }

    UGameplayStatics::ApplyPointDamage(OtherActor, Damage, GetVelocity().GetSafeNormal(), Hit,
        GetInstigatorController(), GetOwner(), nullptr);
    OnProjectileImpact(Hit);
    Destroy();
}
