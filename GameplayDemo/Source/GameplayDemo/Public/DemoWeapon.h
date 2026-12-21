// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DemoWeapon.generated.h"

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

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
