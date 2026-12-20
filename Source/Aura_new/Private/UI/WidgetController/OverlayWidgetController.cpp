// Demo


#include "UI/WidgetController/OverlayWidgetController.h"

#include "GameplayTagsManager.h"
#include "AbilitySystems/AuraAbilitySystemComponent.h"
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
	Cast<UAuraAbilitySystemComponent>(AbilitySystemComponent)->EffectAssetTags.AddLambda([this] (const FGameplayTagContainer& TagContainer)
	{
		for (auto& Tag : TagContainer)
		{
			FGameplayTag GameplayTag= FGameplayTag::RequestGameplayTag(FName("Message"));
			//深tag（子）比较浅tag（父），同父亲tag一致为true
			if (Tag.MatchesTag(GameplayTag))
			{
				FUIWidgetRow* UIWidgetRow=GetDataTableRowByTag<FUIWidgetRow>(MessageWidgetDataTable,Tag);
				MessageWidgetRowDelegate.Broadcast(*UIWidgetRow);
			}
		}
	});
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

template <typename T>
T* UOverlayWidgetController::GetDataTableRowByTag(UDataTable* DataTable, const FGameplayTag& Tag)
{
	return DataTable->FindRow<T>(Tag.GetTagName(),TEXT(""));
}
