// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DemoWeapon.generated.h"

class ADemoProjectile;

UCLASS()
class GAMEPLAYDEMO_API ADemoWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADemoWeapon();
    // Максимальное количество патронов в магазине.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Ammo")
    int32 MagazineCapacity = 30;

    // Текущее количество патронов.
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon|Ammo")
    int32 CurrentAmmo = 0;

    // Пытается выстрелить. Возвращает true, если выстрел выполнен.
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    bool Fire();

    // Заполняет магазин до максимальной ёмкости.
    UFUNCTION(BlueprintCallable, Category = "Weapon")
    void Reload();

    // Патроны вне магазина.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Ammo")
    int32 ReserveAmmo = 60;

    /** Maximum distance of a shot in centimetres. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Shot", meta = (ClampMin = "0.0"))
    float ShotRange = 10000.0f;

    /** Damage applied to the actor hit by a shot. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Shot", meta = (ClampMin = "0.0"))
    float ShotDamage = 25.0f;

    /** Projectile to spawn from the weapon's Muzzle socket. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Shot")
    TSubclassOf<ADemoProjectile> ProjectileClass;

    // Точка, в которую направлен последний успешный выстрел.
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon|Shot")
    FVector LastShotEnd = FVector::ZeroVector;

    /** Blueprint of the physical casing spawned on each successful shot. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Casing")
    TSubclassOf<AActor> CasingClass;

    /** Socket on the weapon mesh; its X axis points in the ejection direction. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Casing")
    FName CasingSocketName = TEXT("EjectSocket");

    /** Initial velocity in centimetres per second. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Casing", meta = (ClampMin = "0.0"))
    float CasingEjectionSpeed = 200.0f;

    /** Time before the casing is removed, in seconds. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon|Casing", meta = (ClampMin = "0.1"))
    float CasingLifetime = 10.0f;

protected:
	void SpawnCasing();
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
