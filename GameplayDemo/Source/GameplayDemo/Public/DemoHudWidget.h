#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DemoHudWidget.generated.h"

class ADemoWeapon;

/** Displays the screen centre and ammunition for the demo's single weapon. */
UCLASS()
class GAMEPLAYDEMO_API UDemoHudWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	/** The level weapon currently used by the demo. */
	TWeakObjectPtr<ADemoWeapon> Weapon;

	/** On-screen ammunition label. */
	UPROPERTY(Transient)
	TObjectPtr<class UTextBlock> AmmoLabel;
};
