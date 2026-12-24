  // Demo


#include "Player/AuraEffectActor.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "AbilitySystems/AuraAbilitySystemComponent.h"
#include "AbilitySystems/AuraAttributeSet.h"


  AAuraEffectActor::AAuraEffectActor()
{

	PrimaryActorTick.bCanEverTick = false;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>("RootComponent"));
}

void AAuraEffectActor::BeginPlay()
{
	Super::BeginPlay();

}

void AAuraEffectActor::ApplyEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect> GameEffectClass)
{
	//静态函数库封装的获取ASC组件实用方法
	//就算没有实现ASC获取接口，也可以获取ASC组件
	UAbilitySystemComponent* TargetASC=UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (!TargetASC)return;
	check(GameEffectClass);
	
	FGameplayEffectContextHandle GameplayEffectContextHandle= TargetASC->MakeEffectContext();
	GameplayEffectContextHandle.AddSourceObject(this);
	
  	const FGameplayEffectSpecHandle GameplayEffectSpecHandle= TargetASC->MakeOutgoingSpec(GameEffectClass,ActorLevel,GameplayEffectContextHandle);
	const  FActiveGameplayEffectHandle ActiveGameplayEffectHandle= TargetASC->ApplyGameplayEffectSpecToSelf(*GameplayEffectSpecHandle.Data.Get());
	
	const bool bIsInfinite=GameplayEffectSpecHandle.Data.Get()->Def.Get()->DurationPolicy==EGameplayEffectDurationType::Infinite;
	if (bIsInfinite && EffectRemoveType==EEffectRemoveType::RemoveOnEndOverlap)
	{
      InfiniteGameEffectMap.Add(ActiveGameplayEffectHandle,TargetASC);
	}
}

void AAuraEffectActor::OnOverlap(AActor* OtherActor)
{
	if (InstantGampalyApplicationType==EEffectApplicationType::ApplyOnOverlap)
	{
		ApplyEffectToTarget(OtherActor,InstantGampalyEffectClass);
	}
	if (DurationGampalyApplicationType==EEffectApplicationType::ApplyOnOverlap)
	{
		ApplyEffectToTarget(OtherActor,DurationGampalyEffectClass);
	}
	if (InfiniteGampalyApplicationType==EEffectApplicationType::ApplyOnOverlap)
	{
		ApplyEffectToTarget(OtherActor,InfiniteGampalyEffectClass);
	}
}

void AAuraEffectActor::OnEndOverlap(AActor* OtherActor)
{
	if (InstantGampalyApplicationType==EEffectApplicationType::ApplyOnEndOverlap)
	{
		ApplyEffectToTarget(OtherActor,InstantGampalyEffectClass);
	}
	if (DurationGampalyApplicationType==EEffectApplicationType::ApplyOnEndOverlap)
	{
		ApplyEffectToTarget(OtherActor,DurationGampalyEffectClass);
	}
	if (InfiniteGampalyApplicationType==EEffectApplicationType::ApplyOnEndOverlap)
	{
		ApplyEffectToTarget(OtherActor,InfiniteGampalyEffectClass);
	}
	if (EffectRemoveType==EEffectRemoveType::RemoveOnEndOverlap)
	{
		UAbilitySystemComponent* TargetASC=UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor);
		if (!TargetASC)return;
		
		TArray<FActiveGameplayEffectHandle> DeletList;
		for (auto HandlePair:InfiniteGameEffectMap)
		{
			if (TargetASC==HandlePair.Value)
			{
				TargetASC->RemoveActiveGameplayEffect(HandlePair.Key,1);
				DeletList.Add(HandlePair.Key);
			}
		}
		for (auto Handle:DeletList)
		{
			InfiniteGameEffectMap.Remove(Handle);
		}
	}
}


