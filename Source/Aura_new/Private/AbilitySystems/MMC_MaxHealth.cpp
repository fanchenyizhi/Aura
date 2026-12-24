// Demo


#include "AbilitySystems/MMC_MaxHealth.h"

#include "AbilitySystems/AuraAttributeSet.h"
#include "Interface/CombatInterface.h"

UMMC_MaxHealth::UMMC_MaxHealth()
{
	VigorDef.AttributeToCapture=UAuraAttributeSet::GetVigorAttribute();
	VigorDef.AttributeSource=EGameplayEffectAttributeCaptureSource::Target;
	VigorDef.bSnapshot=false;
	
	RelevantAttributesToCapture.Add(VigorDef);
}

float UMMC_MaxHealth::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	FAggregatorEvaluateParameters EvaluateParameters;
	EvaluateParameters.TargetTags=Spec.CapturedTargetTags.GetAggregatedTags();
	EvaluateParameters.SourceTags=Spec.CapturedSourceTags.GetAggregatedTags();
	float vigor=0.f;
	GetCapturedAttributeMagnitude(VigorDef,Spec,EvaluateParameters,vigor);
	vigor=FMath::Max(vigor,0.f);
	ICombatInterface* CombatInterface=Cast<ICombatInterface>(Spec.GetContext().GetSourceObject());
	int32 level= CombatInterface->GetActorLevel();
	
	return 80.f+vigor*10.f+level;
}
