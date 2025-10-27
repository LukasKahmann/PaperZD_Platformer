// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "SideScrollerPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class PAPER2D_TEMPLATE_API ASideScrollerPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	// virtual void SetupInputComponent() override;

protected:
	UPROPERTY(EditDefaultsOnly, Category="Input")
	class UInputMappingContext* DefaultMappingContext;
	
	// UPROPERTY(EditDefaultsOnly, Category="Input")
	// class UInputAction* MoveAction;
	//
	// UPROPERTY(EditDefaultsOnly, Category="Input")
	// class UInputAction* JumpAction;
	//
	// UPROPERTY(EditDefaultsOnly, Category="Input")
	// class UInputAction* DashAction;
	//
	// void Move(const FInputActionValue& Value);
	// void StartJump(const FInputActionValue& Value);
	// void StopJump(const FInputActionValue& Value);
	// void Dash(const FInputActionValue& Value);
};
