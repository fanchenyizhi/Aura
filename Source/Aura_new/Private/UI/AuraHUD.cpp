// Demo


#include "UI/AuraHUD.h"

#include "Blueprint/UserWidget.h"
#include "UI/Widget/AuraUserWidget.h"
#include "UI/WidgetController/OverlayWidgetController.h"

UOverlayWidgetController* AAuraHUD::GetOverlayWidgetController(const FWidgetControllerParams& Params)
{
	if (OverlayWidgetController==nullptr)
	{
		OverlayWidgetController=NewObject<UOverlayWidgetController>(this, OverlayWidgetControllerClass);
	    OverlayWidgetController->SetWidgetControllerParams(Params);
	    OverlayWidgetController->BindCallBackToDependencies();
		
	}
	return OverlayWidgetController;
}

void AAuraHUD::InitOverlay(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	checkf(OverlayWidgetClass,TEXT("OverlayWidgetController未初始化"));
	checkf(OverlayWidgetControllerClass,TEXT("OverlayWidgetControllerClass未初始化"));
	UUserWidget* Widget= CreateWidget(GetWorld(),OverlayWidgetClass);
	OverlayWidget=Cast<UAuraUserWidget>(Widget);
	
	FWidgetControllerParams params=FWidgetControllerParams(PC,PS,ASC,AS);
	OverlayWidgetController=GetOverlayWidgetController(params);
	
	OverlayWidget->SetWidgetController(OverlayWidgetController);
	OverlayWidgetController->BroadCastInitionVal();
	OverlayWidget->AddToViewport();
}


