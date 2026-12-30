#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DemoProjectile.generated.h"

class USphereComponent;
class UProjectileMovementComponent;
class UStaticMeshComponent;

/** A visible projectile that deals damage when it hits something. */
UCLASS(Blueprintable)
class GAMEPLAYDEMO_API ADemoProjectile : public AActor
{
    GENERATED_BODY()

public:
    ADemoProjectile();
    void ConfigureShot(float InDamage, AActor* Shooter);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
    TObjectPtr<USphereComponent> Collision;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
    TObjectPtr<UStaticMeshComponent> Visual;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
    TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

    /** Called at the impact point before the projectile is destroyed. */
    UFUNCTION(BlueprintImplementableEvent, Category = "Projectile")
    void OnProjectileImpact(const FHitResult& Hit);

private:
    float Damage = 0.0f;

    UFUNCTION()
    void HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);
};
