// Fill out your copyright notice in the Description page of Project Settings.


#include "DemoWeapon.h"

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

    UE_LOG(LogTemp, Log, TEXT("Shot fired. Ammo remaining: %d"), CurrentAmmo);
    return true;
}

void ADemoWeapon::Reload()
{
    CurrentAmmo = MagazineCapacity;

    UE_LOG(LogTemp, Log, TEXT("Weapon reloaded. Ammo: %d"), CurrentAmmo);
}

