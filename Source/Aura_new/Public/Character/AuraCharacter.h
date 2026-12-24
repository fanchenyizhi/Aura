// Demo

#pragma once

#include "CoreMinimal.h"
#include "Character/AuraCharacterBase.h"
#include "AuraCharacter.generated.h"

class AAuraHUD;
class AAuraPlayerState;
/**
 * 
 */
UCLASS()
class AURA_NEW_API AAuraCharacter : public AAuraCharacterBase
{
	GENERATED_BODY()
	
public:
	AAuraCharacter();
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual int32 GetActorLevel() override;
protected:
	virtual  void InitActorInfo() override;
	
};
