// Demo

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "Interface/CombatInterface.h"
#include "AuraCharacterBase.generated.h"

class UGameplayEffect;
class UAttributeSet;
class UAbilitySystemComponent;

UCLASS(Abstract)
class AURA_NEW_API AAuraCharacterBase : public ACharacter,public IAbilitySystemInterface,public ICombatInterface
{
	GENERATED_BODY()

public:
	AAuraCharacterBase();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UAttributeSet* GetAbilitySet() const{return AttributeSet;};
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere,Category="Combat")
	TObjectPtr<USkeletalMeshComponent> weapon;
	
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
	
	UPROPERTY(BlueprintReadOnly,EditAnywhere)
	TSubclassOf<UGameplayEffect> PrimaryEffect;
	UPROPERTY(BlueprintReadOnly,EditAnywhere)
	TSubclassOf<UGameplayEffect> SecondaryEffect;
	
	void InitializeDefaultAttributes();
	
	void InitializeAttribute(TSubclassOf<UGameplayEffect> GameplayEffectClass,float level);
	
	
	virtual  void InitActorInfo() {};
};
