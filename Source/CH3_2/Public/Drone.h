#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"

#include "Drone.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMeshComponent;
struct FInputActionValue;

UCLASS()
class CH3_2_API ADrone : public APawn
{
	GENERATED_BODY()

public:

	ADrone();

	virtual void Tick(float DeltaTime) override;


protected:

	virtual void SetupPlayerInputComponent(
		class UInputComponent* PlayerInputComponent
	) override;


	// =========================================================
	// Components
	// =========================================================

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Root")
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArmComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* CameraComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SkeletalMesh")
	USkeletalMeshComponent* SkeletalMesh;


	// =========================================================
	// Input
	// =========================================================

	UFUNCTION()
	void Move(const FInputActionValue& Value);

	UFUNCTION()
	void Look(const FInputActionValue& Value);


	// =========================================================
	// Movement
	// =========================================================

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Movement")
	float Speed = 1000.0f;


	// =========================================================
	// Camera
	// =========================================================

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Camera")
	float LookSensitivity = 1.0f;


	// =========================================================
	// Drone Rotation
	// =========================================================

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Drone Rotation")
	float CurrentPitch = 0.0f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Drone Rotation")
	float CurrentRoll = 0.0f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Drone Rotation")
	float TargetPitch = 0.0f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Drone Rotation")
	float TargetRoll = 0.0f;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Drone Rotation")
	float MaxPitch = 15.0f;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Drone Rotation")
	float MaxRoll = 15.0f;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Drone Rotation")
	float RotationInterpSpeed = 5.0f;


	// =========================================================
	// Movement Input
	// =========================================================

	FVector MoveInput = FVector::ZeroVector;


public:

};