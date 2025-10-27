// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "PaperZDCharacter.h"
#include "Components/TimelineComponent.h"
#include "ColorCharPaperZD.generated.h"

/**
 * 
 */
UCLASS()
class PAPER2D_TEMPLATE_API AColorCharPaperZD : public APaperZDCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AColorCharPaperZD();
	virtual void OnDash();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OnBounce(FHitResult Hit);

protected:
	// Camera
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class USpringArmComponent* CameraBoom;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* Camera;

	// Movement	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement");
	bool bIsWallSliding;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement");
	bool bIsDashing;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement");
	bool bJumpBuffered;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement");
	bool bIsGrappling;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement");
	FVector GrapplingPoint;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement");
	float GrappleLength;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement");
	bool bIsGrappleInitiated;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement")
	float DefaultCapsuleHalfHeight;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Movement")
	FTimerHandle CapsuleResizeHandle;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement|Config|Wall");
	float WallSlideSpeed;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement|Config|Wall");
	FVector WallJumpForce;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement|Config|Dash");
	float DashStrength;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement|Config|Bounce")
	float BounceMult = 1.05f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement|Config|Dash")
	UCurveFloat* DashCurve;

	UPROPERTY(EditDefaultsOnly, Category="Movement|Config|Grapple")
	float GrappleAngle = 0.5f;

	UPROPERTY(EditDefaultsOnly, Category="Movement|Config|Grapple")
	float GrappleMaxLength = 1000.f;

	UPROPERTY(EditDefaultsOnly, Category="Movement|Config|Grapple")
	float GrappleMult = 1.0f;

	UPROPERTY(EditDefaultsOnly, Category="Movement|Config|Grapple")
	float GrappleSnapThreshold = 20.f;
	
	UPROPERTY(EditDefaultsOnly, Category="Movement|Config|Grapple")
	float GrappleMinSpeed = 500.f;

	UPROPERTY(EditDefaultsOnly, Category="Movement|Config|Grapple")
	float GrappleInitialSpeed = 500.f;

	// Input
	UPROPERTY(VisibleInstanceOnly, Category = "Input")
	class ASideScrollerPlayerController* PlayerController;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	class UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	class UInputAction* MoveAction;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	class UInputAction* JumpAction;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	class UInputAction* DashAction;

	UPROPERTY(EditDefaultsOnly, Category="Input")
	class UInputAction* GrappleAction;
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// Movement Functions
	virtual void SetupInputComponent();
	virtual void OnJumped_Implementation() override;
	virtual void OnWalkingOffLedge_Implementation(const FVector& PreviousFloorImpactNormal, const FVector& PreviousFloorContactNormal, const FVector& PreviousLocation, float TimeDelta) override;
	virtual void Landed(const FHitResult& Hit) override;
	
	void CheckWall();
	void Move(const FInputActionValue& Value);
	void StartJump(const FInputActionValue& Value);
	void StopJump(const FInputActionValue& Value);
	virtual void Dash(const FInputActionValue& Value);
	void GrappleStarted();
	void GrappleTick();
	void GrappleStopped();
	void IncrementCapsuleResize();
	

};
