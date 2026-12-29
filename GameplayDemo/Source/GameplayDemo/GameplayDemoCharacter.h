// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "GameplayDemoCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputAction;
class UStaticMeshComponent;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A simple player-controllable third person character
 *  Implements a controllable orbiting camera
 */
UCLASS(abstract)
class AGameplayDemoCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;

public:

	/** Constructor */
	AGameplayDemoCharacter();	

	/** Whether the character currently holds a weapon, used by animation Blueprints. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	bool bHasWeapon = true;

	/** Maximum pickup distance in centimetres. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Pickup", meta = (ClampMin = "0.0"))
	float WeaponPickupRange = 200.0f;

	/** Finds the nearest actor of the requested weapon class within pickup range. Returns null when none is found. */
	UFUNCTION(BlueprintCallable, Category = "Weapon|Pickup")
	AActor* FindNearestDroppedWeapon(TSubclassOf<AActor> WeaponClass) const;

	/** Location where a dropped weapon appears, relative to the character. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Pickup")
	FVector WeaponDropOffset = FVector(100.0f, 0.0f, 50.0f);

	/** Drops the equipped weapon and disables input on its gameplay actor. */
	UFUNCTION(BlueprintCallable, Category = "Weapon|Pickup")
	bool DropWeapon(UStaticMeshComponent* WeaponMesh, TSubclassOf<AActor> DroppedWeaponClass);

	/** Picks up the closest dropped weapon and restores the equipped weapon. */
	UFUNCTION(BlueprintCallable, Category = "Weapon|Pickup")
	bool PickupWeapon(UStaticMeshComponent* WeaponMesh, TSubclassOf<AActor> DroppedWeaponClass);

protected:

	/** Initialize input action bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

public:

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

public:

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};

