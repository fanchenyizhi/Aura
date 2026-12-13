// Demo


#include "UI/WidgetController/OverlayWidgetController.h"

#include "AbilitySystems/AuraAttributeSet.h"

void UOverlayWidgetController::BroadCastInitionVal()
{
	const UAuraAttributeSet* AuraAttributeSet=Cast<UAuraAttributeSet>(AttributeSet);
	OnHealthChanged.Broadcast(AuraAttributeSet->GetHealth());
	OnMaxHealthChanged.Broadcast(AuraAttributeSet->GetMaxHealth());
	OnManaChanged.Broadcast(AuraAttributeSet->GetMana());
	OnMaxManaChanged.Broadcast(AuraAttributeSet->GetMaxMana());
}

void UOverlayWidgetController::BindCallBackToDependencies()
{
	const UAuraAttributeSet* AuraAttributeSet= Cast<UAuraAttributeSet>(AttributeSet);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetHealthAttribute())
	.AddUObject(this,&UOverlayWidgetController::HealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetMaxHealthAttribute())
    .AddUObject(this,&UOverlayWidgetController::MaxHealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetManaAttribute())
.AddUObject(this,&UOverlayWidgetController::ManaChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetMaxManaAttribute())
.AddUObject(this,&UOverlayWidgetController::MaxManaChanged);
}

void UOverlayWidgetController::HealthChanged(const FOnAttributeChangeData& Delegate) const
{
	OnHealthChanged.Broadcast(Delegate.NewValue);
}

void UOverlayWidgetController::MaxHealthChanged(const FOnAttributeChangeData& Delegate) const
{
	OnMaxHealthChanged.Broadcast(Delegate.NewValue);
}

 void UOverlayWidgetController::ManaChanged(const FOnAttributeChangeData& Delegate) const
{
	OnManaChanged.Broadcast(Delegate.NewValue);
}

 void UOverlayWidgetController::MaxManaChanged(const FOnAttributeChangeData& Delegate) const
{
	OnMaxManaChanged.Broadcast(Delegate.NewValue);
}