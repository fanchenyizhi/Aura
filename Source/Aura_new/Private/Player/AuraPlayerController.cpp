// Demo


#include "Player/AuraPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Interface/HightLightInterface.h"

AAuraPlayerController::AAuraPlayerController()
{
	bReplicates = true;
}

void AAuraPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	TraceCursor();
}


void AAuraPlayerController::BeginPlay()
{
	Super::BeginPlay();
	UEnhancedInputLocalPlayerSubsystem*	subsystem=ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	//多人游戏其他玩家的组件会为空，不能用断言
	if (subsystem!=nullptr)
	subsystem->AddMappingContext(AuraInputContext,0);
	
	bShowMouseCursor=true;
	DefaultMouseCursor=EMouseCursor::Default;
	
	FInputModeGameAndUI InputModeData;
	InputModeData.SetHideCursorDuringCapture(false);
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputModeData);
}

void AAuraPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UEnhancedInputComponent* EnhancedInputComponent=CastChecked<UEnhancedInputComponent>(InputComponent);
	EnhancedInputComponent->BindAction(MoveAction,ETriggerEvent::Triggered,this,&AAuraPlayerController::Move);
	
}

void AAuraPlayerController::TraceCursor()
{
	FHitResult HitResult;
	GetHitResultUnderCursor(ECC_Visibility,false,HitResult);
	if (!HitResult.bBlockingHit)return;
	PreActor=ThisActor;
	ThisActor=Cast<IHightLightInterface>(HitResult.GetActor());
	/*
	 * 多种情况
	 * 1.Pre为空，this为空
	 * 不做逻辑
	 * 2.Pre为空，this有对象
	 * 该对象高亮
	 * 3.Pre有对象，this为空
	 * 该对象取消高亮
	 * 4.Pre有对象，this也有对象，对象不同
	 * pre取消高亮
	 * this高亮
	 * 5.Pre有对象，this也有对象，对象相同
	 * 不做逻辑
	 */
	if (PreActor==nullptr)
	{
		if (ThisActor!=nullptr)
		{
			ThisActor->HightLight();
		}
	}
	else
	{
		if (ThisActor==nullptr)
		{
			PreActor->CancelHightLight();
		}
		else
		{
			if (PreActor!=ThisActor)
			{
				PreActor->CancelHightLight();
				ThisActor->HightLight();
			}
		}
	}
}

void AAuraPlayerController::Move(const FInputActionValue& inputactionvalue)
{
	const FVector2D InputAxisVector=inputactionvalue.Get<FVector2D>();
	
	const FRotator Rotation=GetControlRotation();
	const FRotator YawRotation(0.f,Rotation.Yaw,0.f);
	
	const FVector ForwardDirection=FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection=FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		ControlledPawn->AddMovementInput(ForwardDirection,InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightDirection,InputAxisVector.X);
	}
}




