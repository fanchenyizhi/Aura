// Demo

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HightLightInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UHightLightInterface : public UInterface
{
	GENERATED_BODY()
};

class AURA_NEW_API IHightLightInterface
{
	GENERATED_BODY()

	
public:
	virtual  void HightLight()=0;
	virtual  void CancelHightLight()=0;
};
