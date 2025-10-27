// Fill out your copyright notice in the Description page of Project Settings.


#include "Paper2D_Template/Public/SideScrollerPlayerController.h"

#include "ColorCharPaperZD.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Character.h"

void ASideScrollerPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem= ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (DefaultMappingContext)
		{
			Subsystem->AddMappingContext(DefaultMappingContext,0);
		}
	}
}

// void ASideScrollerPlayerController::SetupInputComponent()
// {
// 	Super::SetupInputComponent();
//
// 	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
// 	{
// 		if (MoveAction)
// 		{
// 			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASideScrollerPlayerController::Move);
// 		}
// 		if (JumpAction)
// 		{
// 			EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ASideScrollerPlayerController::StartJump);
// 			// EnhancedInput->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ASideScrollerPlayerController::StartJump);
// 			EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ASideScrollerPlayerController::StopJump);
// 		}
// 		if (DashAction)
// 		{
// 			EnhancedInput->BindAction(DashAction, ETriggerEvent::Started, this, &ASideScrollerPlayerController::Dash);
// 		}
// 	}
// }
//
// void ASideScrollerPlayerController::Move(const FInputActionValue& Value)
// {
// 	FVector2D MoveVector = Value.Get<FVector2D>();
// 	// GEngine->AddOnScreenDebugMessage( -1,5.f,FColor::Red,MoveVector.ToString());
// 	if (APawn* ControlledPawn = GetPawn())
// 	{
// 		ControlledPawn->AddMovementInput(FVector3d(1.0,0,0), MoveVector.X);
// 		FRotator RunRotation = MoveVector.X > 0 ? FRotator(0, 0, 0) : FRotator(0, 180, 0);
// 		SetControlRotation(RunRotation);
// 	}
// }
//
// void ASideScrollerPlayerController::StartJump(const FInputActionValue& Value)
// {
// 	if (APawn* ControlledPawn = GetPawn())
// 	{
// 		if (ACharacter* ControlledCharacter = Cast<ACharacter>(ControlledPawn))
// 		{
// 			ControlledCharacter->Jump();
// 		}
// 	}
// }
//
// void ASideScrollerPlayerController::StopJump(const FInputActionValue& Value)
// {
// 	if (APawn* ControlledPawn = GetPawn())
// 	{
// 		if (ACharacter* ControlledCharacter = Cast<ACharacter>(ControlledPawn))
// 		{
// 			ControlledCharacter->StopJumping();
// 		}
// 	}
// }
//
//
// void ASideScrollerPlayerController::Dash(const FInputActionValue& Value)
// {
// 	if (APawn* ControlledPawn = GetPawn())
// 	{
// 		if (AColorCharPaperZD* ControlledCharacter = Cast<AColorCharPaperZD>(ControlledPawn))
// 		{
// 			FVector3d ForwardDir = GetControlRotation().Vector();
// 			FVector3d DashStrength = FVector3d(2500,0,150);
// 			FVector3d LaunchVector = ForwardDir * DashStrength;
// 			ControlledCharacter->LaunchCharacter(LaunchVector, true, false);
// 			ControlledCharacter->OnDash();			
// 		}
// 	}
//}

