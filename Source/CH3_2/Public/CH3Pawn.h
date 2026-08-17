// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "CH3Pawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMesh;
class UCapsuleComponent;
struct FInputActionValue;

UCLASS()
class CH3_2_API ACH3Pawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACH3Pawn();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Root")
	UCapsuleComponent* SceneRoot;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArmComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* CameraComp;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SkeletalMesh")
	USkeletalMeshComponent* SkeletalMesh;


protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	void Move(const FInputActionValue& value);
	UFUNCTION()
	void Look(const FInputActionValue& value);

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Speed")
	float Speed;
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Speed")
	float LookSensitivity;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};