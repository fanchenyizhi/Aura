// Demo

#pragma once

#include "CoreMinimal.h"
#include "Character/AuraCharacterBase.h"
#include "Interface/HightLightInterface.h"
#include "AuraEnemy.generated.h"

/**
 * 
 */
UCLASS()
class AURA_NEW_API AAuraEnemy : public AAuraCharacterBase,public IHightLightInterface
{
	GENERATED_BODY()
	
public:
	virtual void HightLight() override;
	virtual void CancelHightLight() override;
	AAuraEnemy();
protected:
	virtual void BeginPlay() override;
	virtual  void InitActorInfo() override; 
};
