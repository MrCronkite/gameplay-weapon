// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

#include "GameplayDemoCharacter.h"
#include "DemoWeapon.h"
#include "EngineUtils.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameplayDemo.h"

AGameplayDemoCharacter::AGameplayDemoCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

AActor* AGameplayDemoCharacter::FindNearestDroppedWeapon(TSubclassOf<AActor> WeaponClass) const
{
	if (!WeaponClass || !GetWorld() || WeaponPickupRange <= 0.0f)
	{
		return nullptr;
	}

	AActor* NearestWeapon = nullptr;
	float NearestDistanceSquared = FMath::Square(WeaponPickupRange);
	for (TActorIterator<AActor> It(GetWorld(), WeaponClass); It; ++It)
	{
		AActor* Candidate = *It;
		if (!IsValid(Candidate) || Candidate == this)
		{
			continue;
		}
		const float DistanceSquared = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
		if (DistanceSquared < NearestDistanceSquared)
		{
			NearestDistanceSquared = DistanceSquared;
			NearestWeapon = Candidate;
		}
	}
	return NearestWeapon;
}

namespace
{
	ADemoWeapon* FindWeaponLogic(UWorld* World)
	{
		if (World)
		{
			for (TActorIterator<ADemoWeapon> It(World); It; ++It)
			{
				if (IsValid(*It))
				{
					return *It;
				}
			}
		}
		return nullptr;
	}
}

bool AGameplayDemoCharacter::DropWeapon(UStaticMeshComponent* WeaponMesh, TSubclassOf<AActor> DroppedWeaponClass)
{
	if (!bHasWeapon || !IsValid(WeaponMesh) || !DroppedWeaponClass || !GetWorld())
	{
		return false;
	}

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	ADemoWeapon* WeaponLogic = FindWeaponLogic(GetWorld());
	if (!PlayerController || !WeaponLogic)
	{
		UE_LOG(LogGameplayDemo, Warning, TEXT("Cannot drop weapon: player controller or DemoWeapon actor is missing."));
		return false;
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FVector SpawnLocation = GetActorTransform().TransformPosition(WeaponDropOffset);
	AActor* DroppedWeapon = GetWorld()->SpawnActor<AActor>(DroppedWeaponClass, SpawnLocation, GetActorRotation(), SpawnParameters);
	if (!IsValid(DroppedWeapon))
	{
		return false;
	}

	WeaponLogic->DisableInput(PlayerController);
	WeaponMesh->SetVisibility(false, true);
	bHasWeapon = false;
	return true;
}

bool AGameplayDemoCharacter::PickupWeapon(UStaticMeshComponent* WeaponMesh, TSubclassOf<AActor> DroppedWeaponClass)
{
	if (bHasWeapon || !IsValid(WeaponMesh) || !GetWorld())
	{
		return false;
	}

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	ADemoWeapon* WeaponLogic = FindWeaponLogic(GetWorld());
	AActor* DroppedWeapon = FindNearestDroppedWeapon(DroppedWeaponClass);
	if (!PlayerController || !WeaponLogic || !IsValid(DroppedWeapon) || !DroppedWeapon->Destroy())
	{
		return false;
	}

	WeaponMesh->SetVisibility(true, true);
	bHasWeapon = true;
	WeaponLogic->EnableInput(PlayerController);
	return true;
}

void AGameplayDemoCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AGameplayDemoCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AGameplayDemoCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AGameplayDemoCharacter::Look);
	}
	else
	{
		UE_LOG(LogGameplayDemo, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AGameplayDemoCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AGameplayDemoCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void AGameplayDemoCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AGameplayDemoCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AGameplayDemoCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void AGameplayDemoCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}
