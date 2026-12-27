#include "DemoHudWidget.h"

#include "DemoWeapon.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "EngineUtils.h"

void UDemoHudWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass());
	WidgetTree->RootWidget = Canvas;

	UTextBlock* Crosshair = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	Crosshair->SetText(FText::FromString(TEXT("+")));
	Crosshair->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	FSlateFontInfo CrosshairFont = Crosshair->GetFont();
	CrosshairFont.Size = 24;
	CrosshairFont.OutlineSettings.OutlineSize = 1;
	CrosshairFont.OutlineSettings.OutlineColor = FLinearColor::Black;
	Crosshair->SetFont(CrosshairFont);
	UCanvasPanelSlot* CrosshairSlot = Canvas->AddChildToCanvas(Crosshair);
	CrosshairSlot->SetAnchors(FAnchors(0.5f, 0.5f));
	CrosshairSlot->SetAlignment(FVector2D(0.5f, 0.5f));
	CrosshairSlot->SetAutoSize(true);

	AmmoLabel = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	AmmoLabel->SetText(FText::FromString(TEXT("Ammo: -- / --")));
	AmmoLabel->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	UCanvasPanelSlot* AmmoSlot = Canvas->AddChildToCanvas(AmmoLabel);
	AmmoSlot->SetAnchors(FAnchors(1.0f, 1.0f));
	AmmoSlot->SetAlignment(FVector2D(1.0f, 1.0f));
	AmmoSlot->SetPosition(FVector2D(-32.0f, -32.0f));
	AmmoSlot->SetAutoSize(true);
}

void UDemoHudWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!Weapon.IsValid() && GetWorld())
	{
		TActorIterator<ADemoWeapon> It(GetWorld());
		if (It)
		{
			Weapon = *It;
		}
	}
	if (AmmoLabel && Weapon.IsValid())
	{
		AmmoLabel->SetText(FText::FromString(FString::Printf(TEXT("Ammo: %d / %d"),
			Weapon->CurrentAmmo, Weapon->ReserveAmmo)));
	}
	else if (AmmoLabel)
	{
		AmmoLabel->SetText(FText::FromString(TEXT("Ammo: -- / --")));
	}
}
