// Demo


#include "Character/AuraEnemy.h"

#include "AbilitySystems/AuraAbilitySystemComponent.h"
#include "AbilitySystems/AuraAttributeSet.h"
#include "Aura_new/Aura_new.h"


AAuraEnemy::AAuraEnemy()
{
	AbilitySystemComponent=CreateDefaultSubobject<UAuraAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	
	AttributeSet=CreateDefaultSubobject<UAuraAttributeSet>("AttributeSet");
}

int32 AAuraEnemy::GetActorLevel()
{
	return Level;
}

void AAuraEnemy::BeginPlay()
{
	Super::BeginPlay();
	InitActorInfo();
}

void AAuraEnemy::InitActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this,this);
	Cast<UAuraAbilitySystemComponent>(AbilitySystemComponent)->ActorInfoSet();
}

void AAuraEnemy::HightLight()
{
	GetMesh()->SetRenderCustomDepth(true);
	GetMesh()->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
	weapon->SetRenderCustomDepth(true);
	weapon->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
	
}

void AAuraEnemy::CancelHightLight()
{
	GetMesh()->SetRenderCustomDepth(false);
	weapon->SetRenderCustomDepth(false);
}
