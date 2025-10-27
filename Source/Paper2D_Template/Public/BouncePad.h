// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ColorCharPaperZD.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "BouncePad.generated.h"

UCLASS()
class PAPER2D_TEMPLATE_API ABouncePad : public AActor
{
	GENERATED_BODY()

public:
	ABouncePad();

protected:
	virtual void BeginPlay() override;

	UPROPERTY()
	USceneComponent* DefaultSceneComponent ;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sprite");
	class UPaperFlipbookComponent* FlipbookComponent ;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Mesh")
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Mesh")
	class UBoxComponent* BoxCollision;

	UPROPERTY(EditDefaultsOnly, Category="Physics")
	float BounceMult = 1.2f;

	UFUNCTION(BlueprintCallable, Category = "BouncePad")
	void Bounce(AColorCharPaperZD* Character, FHitResult Hit);

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
