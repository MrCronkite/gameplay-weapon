// Fill out your copyright notice in the Description page of Project Settings.


#include "DemoWeapon.h"
#include "DemoProjectile.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ADemoWeapon::ADemoWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ADemoWeapon::BeginPlay()
{
	Super::BeginPlay();

    CurrentAmmo = MagazineCapacity;
}

// Called every frame
void ADemoWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

bool ADemoWeapon::Fire()
{
    if (CurrentAmmo <= 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("Magazine is empty"));
        return false;
    }

    APlayerController* Controller = UGameplayStatics::GetPlayerController(this, 0);
    ACharacter* Character = Controller ? Cast<ACharacter>(Controller->GetPawn()) : nullptr;
    if (!ProjectileClass || !IsValid(Character) || !GetWorld())
    {
        UE_LOG(LogTemp, Warning, TEXT("Cannot fire: projectile class or player character is missing."));
        return false;
    }

    UStaticMeshComponent* WeaponMesh = nullptr;
    TInlineComponentArray<UStaticMeshComponent*> Meshes(Character);
    for (UStaticMeshComponent* Mesh : Meshes)
    {
        if (IsValid(Mesh) && Mesh->DoesSocketExist(TEXT("Muzzle")))
        {
            WeaponMesh = Mesh;
            break;
        }
    }
    if (!WeaponMesh)
    {
        UE_LOG(LogTemp, Warning, TEXT("Cannot fire: Muzzle socket not found on the character's weapon."));
        return false;
    }

    FVector ViewLocation;
    FRotator ViewRotation;
    Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
    const FVector End = ViewLocation + ViewRotation.Vector() * ShotRange;
    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);
    Params.AddIgnoredActor(Character);
    const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, End, ECC_Visibility, Params);
    const FVector AimPoint = bHit ? Hit.ImpactPoint : End;
    const FVector MuzzleLocation = WeaponMesh->GetSocketLocation(TEXT("Muzzle"));
    const FVector Direction = (AimPoint - MuzzleLocation).GetSafeNormal();
    if (Direction.IsNearlyZero())
    {
        return false;
    }

    const FTransform SpawnTransform(Direction.Rotation(), MuzzleLocation);
    ADemoProjectile* Projectile = GetWorld()->SpawnActorDeferred<ADemoProjectile>(ProjectileClass,
        SpawnTransform, this, Character, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
    if (!Projectile)
    {
        return false;
    }
    Projectile->ConfigureShot(ShotDamage, Character);
    Projectile->FinishSpawning(SpawnTransform);
    LastShotEnd = AimPoint;
    --CurrentAmmo;
    SpawnCasing();

    UE_LOG(LogTemp, Log, TEXT("Shot fired. Ammo remaining: %d"), CurrentAmmo);
    return true;
}

void ADemoWeapon::SpawnCasing()
{
    if (!CasingClass || !GetWorld())
    {
        return;
    }

    ACharacter* Character = UGameplayStatics::GetPlayerCharacter(this, 0);
    if (!IsValid(Character))
    {
        return;
    }

    TInlineComponentArray<UStaticMeshComponent*> Meshes(Character);
    for (UStaticMeshComponent* Mesh : Meshes)
    {
        if (!IsValid(Mesh) || !Mesh->DoesSocketExist(CasingSocketName))
        {
            continue;
        }

        const FTransform SocketTransform = Mesh->GetSocketTransform(CasingSocketName, RTS_World);
        FActorSpawnParameters SpawnParameters;
        SpawnParameters.Owner = Character;
        SpawnParameters.Instigator = Character;
        SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AActor* Casing = GetWorld()->SpawnActor<AActor>(CasingClass, SocketTransform, SpawnParameters);
        if (IsValid(Casing))
        {
            Casing->SetLifeSpan(FMath::Max(CasingLifetime, 0.1f));
            if (UPrimitiveComponent* Root = Cast<UPrimitiveComponent>(Casing->GetRootComponent()))
            {
                if (Root->IsSimulatingPhysics())
                {
                    Root->AddImpulse(SocketTransform.GetRotation().GetForwardVector() * CasingEjectionSpeed, NAME_None, true);
                }
            }
        }
        return;
    }
    UE_LOG(LogTemp, Warning, TEXT("Casing socket '%s' was not found on the character's static meshes."), *CasingSocketName.ToString());
}

void ADemoWeapon::Reload()
{
    // Сколько патронов нужно, чтобы заполнить магазин.
    const int32 AmmoNeeded = MagazineCapacity - CurrentAmmo;

    // Нельзя перезарядить полный магазин или оружие без запаса.
    if (AmmoNeeded <= 0 || ReserveAmmo <= 0)
    {
        return;
    }

    // Берём только то количество, которое есть в запасе.
    const int32 AmmoToLoad = FMath::Min(AmmoNeeded, ReserveAmmo);

    CurrentAmmo += AmmoToLoad;
    ReserveAmmo -= AmmoToLoad;

    UE_LOG(
        LogTemp,
        Log,
        TEXT("Reloaded. Magazine: %d, Reserve: %d"),
        CurrentAmmo,
        ReserveAmmo
    );
}
