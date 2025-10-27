// Fill out your copyright notice in the Description page of Project Settings.


#include "ColorCharPaperZD.h"

#include <string>

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "PaperZDAnimationComponent.h"
#include "PaperZDAnimInstance.h"
#include "SideScrollerPlayerController.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/KismetSystemLibrary.h"
AColorCharPaperZD::AColorCharPaperZD()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Default Values

	// CameraBoom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 500.0;
	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->bDoCollisionTest = false;
	CameraBoom->SetWorldRotation(FRotator(0,-90,0));
	CameraBoom->bInheritPitch = false;
	CameraBoom->bInheritYaw   = false;
	CameraBoom->bInheritRoll  = false;

	// Camera
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;
	Camera->SetProjectionMode(ECameraProjectionMode::Orthographic);
	Camera->OrthoWidth = 700.0f;

	// CharacterMovement
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->SetPlaneConstraintNormal(FVector3d(0.0f, 1.0f, 0.0f));
	WallSlideSpeed = -60.f;
	WallJumpForce = FVector(750.f,0.f, 1500.f);
	DashStrength = 1500.f;
	DefaultCapsuleHalfHeight = GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
	

}

void AColorCharPaperZD::BeginPlay()
{
	Super::BeginPlay();
	SetupInputComponent();
}

void AColorCharPaperZD::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CheckWall(); 
}

void AColorCharPaperZD::SetupInputComponent()
{
	PlayerController = Cast<ASideScrollerPlayerController>(GetController());
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (MoveAction)
		{
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AColorCharPaperZD::Move);
		}
		if (JumpAction)
		{
			EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &AColorCharPaperZD::StartJump);
			// EnhancedInput->BindAction(JumpAction, ETriggerEvent::Triggered, this, &AColorCharPaperZD::StartJump);
			EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &AColorCharPaperZD::StopJump);
		}
		if (DashAction)
		{
			EnhancedInput->BindAction(DashAction, ETriggerEvent::Started, this, &AColorCharPaperZD::Dash);
		}
		if (GrappleAction)
		{
			EnhancedInput->BindAction(GrappleAction, ETriggerEvent::Started, this, &AColorCharPaperZD::GrappleStarted);
			EnhancedInput->BindAction(GrappleAction, ETriggerEvent::Triggered, this, &AColorCharPaperZD::GrappleTick);
			EnhancedInput->BindAction(GrappleAction, ETriggerEvent::Completed, this, &AColorCharPaperZD::GrappleStopped);
		}
	}
}

void AColorCharPaperZD::Move(const FInputActionValue& Value)
{
	FVector2D MoveVector = Value.Get<FVector2D>();
	// GEngine->AddOnScreenDebugMessage( -1,5.f,FColor::Red,MoveVector.ToString());
		AddMovementInput(FVector3d(1.0,0,0), MoveVector.X);
		FRotator RunRotation = MoveVector.X > 0 ? FRotator(0, 0, 0) : FRotator(0, 180, 0);
		PlayerController->SetControlRotation(RunRotation);
}

void AColorCharPaperZD::StartJump(const FInputActionValue& Value)
{
	if(bIsWallSliding)
	{
		FVector LaunchDirection = FVector(GetActorForwardVector().X * -1 * WallJumpForce.X,WallJumpForce.Y,WallJumpForce.Z);
		LaunchCharacter(LaunchDirection,true,true);
		PlayerController->SetControlRotation(LaunchDirection.X > 0 ? FRotator(0, 0, 0) : FRotator(0, 180, 0));
	}
	else
	{
		if(bIsDashing){
			bJumpBuffered = true;
		}
		else
		{
			if (bIsGrappling)
			{
				
			}
			else
			{
				Jump();
			}
			
		}
	}
	
	
}

void AColorCharPaperZD::StopJump(const FInputActionValue& Value)
{
	StopJumping();
}

void AColorCharPaperZD::Dash(const FInputActionValue& Value)
{
	bJumpBuffered = false;
	FVector3d ForwardDir = GetControlRotation().Vector();
	if (bIsWallSliding)
	{
		ForwardDir.X = ForwardDir.X * -1;
		PlayerController->SetControlRotation(ForwardDir.X > 0 ? FRotator(0, 0, 0) : FRotator(0, 180, 0));
	}
	OnDash();			
}

void AColorCharPaperZD::GrappleStarted()
{
	FHitResult HitResult;
	const FVector GrappleDir = FMath::Lerp(GetActorForwardVector(), GetActorUpVector(), GrappleAngle).GetSafeNormal();
	const FVector GrappleStart = GetActorLocation();
	const FVector GrappleEnd = GetActorLocation() + GrappleDir * GrappleMaxLength;
	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(this);
	const bool bHit = UKismetSystemLibrary::LineTraceSingle(
		GetWorld(),
		GrappleStart,
		GrappleEnd,
		TraceTypeQuery1,
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::ForDuration,
		HitResult,
		true,
		FLinearColor::Red,
		FLinearColor::Green,
		5.f
	);
	if (bHit)
	{
		GetCapsuleComponent()->SetCapsuleHalfHeight(DefaultCapsuleHalfHeight,true);
		bIsGrappling = true;
		GrapplingPoint = HitResult.ImpactPoint;
		GrappleLength = (GrapplingPoint - GrappleStart).Size();
		// UKismetSystemLibrary::PrintString( this, FString::SanitizeFloat(GrappleLength), true, true, FLinearColor::Green,5.f);
	}
}

void AColorCharPaperZD::GrappleTick()
{
	if (GetCharacterMovement()->MovementMode == MOVE_Walking and GetVelocity().Size() == 0.0f)
	{
		GrappleStopped();
	}
	if (bIsGrappling and GetCharacterMovement()->MovementMode != MOVE_Walking)
	{
		const FVector GrappleDir = (GetActorLocation() - GrapplingPoint).GetSafeNormal();
		const float CurrentDistance = (GetActorLocation() - GrapplingPoint).Size();
		if (CurrentDistance > GrappleLength)
		{
			const FVector CorrectedPosition = GrapplingPoint + GrappleDir * GrappleLength;
			SetActorLocation(CorrectedPosition);
		}
		const FVector Velocity = GetVelocity();
		const float Radial = FVector::DotProduct(Velocity, GrappleDir);
		const FVector RadialVel  = Radial * GrappleDir;
		FVector TangentVel = (Velocity - RadialVel) * GrappleMult;

		if (!bIsGrappleInitiated)
		{
			bIsGrappleInitiated = true;
			DefaultCapsuleHalfHeight = GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
			GetCapsuleComponent()->SetCapsuleHalfHeight(DefaultCapsuleHalfHeight/2); 
			float TangentSpeed = TangentVel.Size();
			FString Msg = FString::Printf(TEXT("Float Value: %f"), TangentSpeed);
			// GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, Msg);
			if (TangentSpeed < GrappleInitialSpeed)
			{
				TangentVel = TangentVel.GetSafeNormal() * GrappleInitialSpeed;
			}
		}
		GetCharacterMovement()-> Velocity = TangentVel;
		if (GetActorLocation().Z > GrapplingPoint.Z + GrappleSnapThreshold)
		{
			GrappleStopped();
		}
	}
}

void AColorCharPaperZD::GrappleStopped()
{
	// UKismetSystemLibrary::PrintString( this,"GrappleStopped", true, true, FLinearColor::Green,5.f);
	bIsGrappling = false;
	GrappleLength = 0;
	bIsGrappleInitiated = false;
	GetWorldTimerManager().SetTimer(
		CapsuleResizeHandle,
		this,
		&AColorCharPaperZD::IncrementCapsuleResize,
		0.01f,
		true
	);
	
}

void AColorCharPaperZD::IncrementCapsuleResize()
{
	float CurrentHalfHeight = GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
	float NewHalfHeight = FMath::FInterpConstantTo(CurrentHalfHeight, DefaultCapsuleHalfHeight,0.01f, 200 );

	GetCapsuleComponent()->SetCapsuleHalfHeight(NewHalfHeight,true);

	if (FMath::IsNearlyEqual(NewHalfHeight, DefaultCapsuleHalfHeight,0.1f))
	{
		GetWorldTimerManager().ClearTimer(CapsuleResizeHandle);
	}
}

void AColorCharPaperZD::OnJumped_Implementation()
{
	Super::OnJumped_Implementation();

	if (JumpCurrentCount == 1)
	{
		GetAnimationComponent()->GetAnimInstance()->JumpToNode(FName("Airborne"));
	} else
	{
		GetAnimationComponent()->GetAnimInstance()->JumpToNode(FName("DoubleJump"));
	}

	
}

void AColorCharPaperZD::OnWalkingOffLedge_Implementation(const FVector& PreviousFloorImpactNormal,
	const FVector& PreviousFloorContactNormal, const FVector& PreviousLocation, float TimeDelta)
{
	Super::OnWalkingOffLedge_Implementation(PreviousFloorImpactNormal, PreviousFloorContactNormal, PreviousLocation,
	                                        TimeDelta);

	GetAnimationComponent()->GetAnimInstance()->JumpToNode(FName("Airborne"));
	
}

void AColorCharPaperZD::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);
	GetAnimationComponent()->GetAnimInstance()->JumpToNode(FName("Landed"));
	// GetCharacterMovement()->StopMovementImmediately();
	
}

void AColorCharPaperZD::OnBounce_Implementation(FHitResult Hit)
{
	FVector ApproachVelocity = GetVelocity();
	FVector Normal = Hit.Normal.GetSafeNormal();
	float Dot = FVector::DotProduct(ApproachVelocity, Normal);
	FVector BounceVelocity = ApproachVelocity - 2 * Dot * Normal;
	BounceVelocity = BounceMult * BounceVelocity;
	GetMovementComponent()->Velocity = BounceVelocity;
	FVector BounceNormal = BounceVelocity.GetSafeNormal();
	FVector BounceDirection = Hit.ImpactPoint + BounceNormal*200.f;
	// FHitResult HitResult;
	// FCollisionQueryParams TraceParams;
	// TraceParams.AddIgnoredActor(this);
	// bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult,Hit.ImpactPoint, BounceVelocity,ECC_WorldStatic,TraceParams);
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, BounceVelocity.ToString());
	DrawDebugLine(GetWorld(),Hit.ImpactPoint, BounceDirection ,FColor::Red,false,5.f,0,2.f);
	JumpCurrentCount = 0;
}

void AColorCharPaperZD::CheckWall()
{
	const FVector Start = GetActorLocation();
	const FVector End = Start + GetActorForwardVector() * 40.f;
	FHitResult Hit;
	FCollisionObjectQueryParams ObjectQueryParams;
	ObjectQueryParams.AddObjectTypesToQuery((ECC_WorldStatic));

	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByObjectType(Hit, Start, End, ObjectQueryParams, CollisionParams);

	if (bHit and !(GetCharacterMovement()->MovementMode == MOVE_Walking))
	{
		bIsWallSliding = true;
		bJumpBuffered = false;
		bIsGrappling = false;
		JumpCurrentCount = 0;
		if (GetVelocity().Z <= 0)
		{
			GetMovementComponent()->Velocity = FVector(GetVelocity().X, GetVelocity().Y, FMath::Max(GetVelocity().Z, WallSlideSpeed));
		}
		
		// GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, "Hit ");
	}
	else
	{
		bIsWallSliding = false;
	}
}

void AColorCharPaperZD::OnDash()
{
	GetAnimationComponent()->GetAnimInstance()->JumpToNode(FName("Dashed"));
}






