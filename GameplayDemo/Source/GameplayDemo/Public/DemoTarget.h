#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DemoTarget.generated.h"

class UStaticMeshComponent;

/** A simple target that disappears after receiving enough damage. */
UCLASS()
class GAMEPLAYDEMO_API ADemoTarget : public AActor
{
	GENERATED_BODY()

public:
	ADemoTarget();

	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;

protected:
	/** Visible and hittable target mesh. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Target")
	TObjectPtr<UStaticMeshComponent> TargetMesh;

	/** Health remaining before the target disappears. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Target", meta = (ClampMin = "1.0"))
	float Health = 100.0f;
};
