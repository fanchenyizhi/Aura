// Demo

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "AuraAttributeSet.generated.h"

USTRUCT(BlueprintType)
struct FEffectProperties
{
	GENERATED_BODY()
	//source 是效果来源对象
	//target 是效果作用对象
	UPROPERTY()
	const UAbilitySystemComponent* SourceASC=nullptr;
	UPROPERTY()
	const UAbilitySystemComponent* TargetASC=nullptr;
	UPROPERTY()
	const AActor* SourceAvatarActor=nullptr;
	UPROPERTY()
	const AActor* TargetAvatarActor=nullptr;
	UPROPERTY()
	const AController* SourceController=nullptr;
	UPROPERTY()
	const AController* TargetController=nullptr;
	UPROPERTY()
	const ACharacter* SourceCharacter=nullptr;
	UPROPERTY()
	const ACharacter* TargetCharacter=nullptr;
	FGameplayEffectContextHandle EffectContext;
	FEffectProperties(){}

};
/**
 * 
 */
UCLASS()
class AURA_NEW_API UAuraAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	UAuraAttributeSet();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing=OnRep_Health,Category="Vital Attributes")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS_BASIC(UAuraAttributeSet,Health)

	UPROPERTY(BlueprintReadOnly,ReplicatedUsing=OnRep_MaxHealth,Category="Vital Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS_BASIC(UAuraAttributeSet,MaxHealth)
	
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing=OnRep_Mana,Category="Vital Attributes")
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS_BASIC(UAuraAttributeSet,Mana)
	
	UPROPERTY(BlueprintReadOnly,ReplicatedUsing=OnRep_MaxMana,Category="Vital Attributes")
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS_BASIC(UAuraAttributeSet,MaxMana)
private:
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldHealth) const;
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const;
	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldMana) const;
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana) const;
	
	FEffectProperties GetEffectProperties(const struct FGameplayEffectModCallbackData& Data,FEffectProperties& EffectProperties) const;
};
