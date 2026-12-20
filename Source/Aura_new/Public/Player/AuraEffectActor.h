// Demo

#pragma once

#include "CoreMinimal.h"
#include "ActiveGameplayEffectHandle.h"
#include "GameFramework/Actor.h"
#include "AuraEffectActor.generated.h"

class UAbilitySystemComponent;
class UGameplayEffect;
class USphereComponent;

UENUM(BlueprintType)
enum class EEffectApplicationType :uint8
{
	DontApply,
	ApplyOnOverlap,
	ApplyOnEndOverlap,
};
UENUM(BlueprintType)
enum class EEffectRemoveType :uint8
{
	DontRemove,
	RemoveOnEndOverlap,
};

UCLASS()
class AURA_NEW_API AAuraEffectActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AAuraEffectActor();
    
protected:

	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintCallable)
	void ApplyEffectToTarget(AActor* TargetActor,TSubclassOf<UGameplayEffect> GameEffectClass);
	
	UFUNCTION(BlueprintCallable)
	void OnOverlap(AActor* OtherActor);
	
	UFUNCTION(BlueprintCallable)
	void OnEndOverlap(AActor* OtherActor);
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Applied Effect")
	TSubclassOf<UGameplayEffect> InstantGampalyEffectClass;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Applied Effect")
	EEffectApplicationType InstantGampalyApplicationType=EEffectApplicationType::DontApply;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Applied Effect")
	TSubclassOf<UGameplayEffect> DurationGampalyEffectClass;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Applied Effect")
	EEffectApplicationType DurationGampalyApplicationType=EEffectApplicationType::DontApply;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Applied Effect")
	TSubclassOf<UGameplayEffect> InfiniteGampalyEffectClass;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Applied Effect")
	EEffectApplicationType InfiniteGampalyApplicationType=EEffectApplicationType::DontApply;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Applied Effect")
	EEffectRemoveType EffectRemoveType=EEffectRemoveType::DontRemove;
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Applied Effect")
	float ActorLevel=1.0f;
private:
	TMap<FActiveGameplayEffectHandle,UAbilitySystemComponent*> InfiniteGameEffectMap;

};
