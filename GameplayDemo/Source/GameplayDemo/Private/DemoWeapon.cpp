// Fill out your copyright notice in the Description page of Project Settings.


#include "DemoWeapon.h"
#include "DrawDebugHelpers.h"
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

    --CurrentAmmo;

    if (APlayerController* Controller = UGameplayStatics::GetPlayerController(this, 0))
    {
        FVector ViewLocation;
        FRotator ViewRotation;
        Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
        const FVector End = ViewLocation + ViewRotation.Vector() * ShotRange;
        FHitResult Hit;
        FCollisionQueryParams Params;
        Params.AddIgnoredActor(this);
        Params.AddIgnoredActor(Controller->GetPawn());
        const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, End, ECC_Visibility, Params);
        DrawDebugLine(GetWorld(), ViewLocation, bHit ? Hit.ImpactPoint : End, FColor::Red, false, 0.3f, 0, 1.5f);
        if (bHit)
        {
            UGameplayStatics::ApplyPointDamage(Hit.GetActor(), ShotDamage, ViewRotation.Vector(), Hit,
                Controller, this, nullptr);
        }
    }

    UE_LOG(LogTemp, Log, TEXT("Shot fired. Ammo remaining: %d"), CurrentAmmo);
    return true;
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
