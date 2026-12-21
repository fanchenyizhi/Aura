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
	.AddLambda([this](const FOnAttributeChangeData& Delegate)
	{
		OnHealthChanged.Broadcast(Delegate.NewValue);
	});
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetMaxHealthAttribute())
	.AddLambda([this](const FOnAttributeChangeData& Delegate)
	{
		OnMaxHealthChanged.Broadcast(Delegate.NewValue);
	});
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetManaAttribute())
	.AddLambda([this](const FOnAttributeChangeData& Delegate)
		{
		OnManaChanged.Broadcast(Delegate.NewValue);
		});
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(AuraAttributeSet->GetMaxManaAttribute())
	.AddLambda([this](const FOnAttributeChangeData& Delegate)
		{
		OnMaxManaChanged.Broadcast(Delegate.NewValue);
		});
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
template <typename T>
T* UOverlayWidgetController::GetDataTableRowByTag(UDataTable* DataTable, const FGameplayTag& Tag)
{
	return DataTable->FindRow<T>(Tag.GetTagName(),TEXT(""));
}
