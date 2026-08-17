#include "Drone.h"

#include "CH3PlayerController.h"
#include "EnhancedInputComponent.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SkeletalMeshComponent.h"


ADrone::ADrone()
{
	PrimaryActorTick.bCanEverTick = true;


	// =========================================================
	// Root
	// =========================================================

	SceneRoot = CreateDefaultSubobject<USceneComponent>(
		TEXT("SceneRoot")
	);

	RootComponent = SceneRoot;


	// =========================================================
	// Mesh
	// =========================================================

	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(
		TEXT("SkeletalMesh")
	);

	SkeletalMesh->SetupAttachment(SceneRoot);


	// =========================================================
	// Spring Arm
	// =========================================================

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(
		TEXT("SpringArm")
	);

	SpringArmComp->SetupAttachment(SceneRoot);

	SpringArmComp->TargetArmLength = 500.0f;

	SpringArmComp->bUsePawnControlRotation = true;


	// =========================================================
	// Camera
	// =========================================================

	CameraComp = CreateDefaultSubobject<UCameraComponent>(
		TEXT("Camera")
	);

	CameraComp->SetupAttachment(
		SpringArmComp,
		USpringArmComponent::SocketName
	);

	CameraComp->bUsePawnControlRotation = false;
}


// =========================================================
// Tick
// =========================================================

void ADrone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	// =========================================================
	// Pitch / Roll 목표값
	// =========================================================

	// W → X +1 → Pitch -
	// S → X -1 → Pitch +
	TargetPitch = -MoveInput.X * MaxPitch;


	// A → Y -1 → Roll -
	// D → Y +1 → Roll +
	TargetRoll = MoveInput.Y * MaxRoll;


	// =========================================================
	// 기체 기울기
	// =========================================================

	CurrentPitch = FMath::FInterpTo(
		CurrentPitch,
		TargetPitch,
		DeltaTime,
		RotationInterpSpeed
	);

	CurrentRoll = FMath::FInterpTo(
		CurrentRoll,
		TargetRoll,
		DeltaTime,
		RotationInterpSpeed
	);


	// =========================================================
	// Camera Yaw만 가져오기
	// =========================================================

	float CameraYaw = 0.0f;

	if (Controller)
	{
		CameraYaw =
			Controller->GetControlRotation().Yaw;
	}


	// =========================================================
	// Drone Rotation
	// =========================================================

	FRotator DroneRotation;

	DroneRotation.Pitch = CurrentPitch;
	DroneRotation.Yaw = CameraYaw;
	DroneRotation.Roll = CurrentRoll;

	SetActorRotation(DroneRotation);
}


// =========================================================
// Input
// =========================================================

void ADrone::SetupPlayerInputComponent(
	UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(
		PlayerInputComponent
	);


	UEnhancedInputComponent* EnhancedInput =
		Cast<UEnhancedInputComponent>(
			PlayerInputComponent
		);

	if (!EnhancedInput)
	{
		return;
	}


	ACH3PlayerController* PlayerController =
		Cast<ACH3PlayerController>(
			GetController()
		);

	if (!PlayerController)
	{
		return;
	}


	// =========================================================
	// Move
	// =========================================================

	if (PlayerController->MoveAction)
	{
		EnhancedInput->BindAction(
			PlayerController->MoveAction,
			ETriggerEvent::Triggered,
			this,
			&ADrone::Move
		);

		EnhancedInput->BindAction(
			PlayerController->MoveAction,
			ETriggerEvent::Completed,
			this,
			&ADrone::Move
		);

		EnhancedInput->BindAction(
			PlayerController->MoveAction,
			ETriggerEvent::Canceled,
			this,
			&ADrone::Move
		);
	}


	// =========================================================
	// Look
	// =========================================================

	if (PlayerController->LookAction)
	{
		EnhancedInput->BindAction(
			PlayerController->LookAction,
			ETriggerEvent::Triggered,
			this,
			&ADrone::Look
		);
	}
}


// =========================================================
// Move
// =========================================================

void ADrone::Move(const FInputActionValue& Value)
{
	if (!Controller)
	{
		return;
	}


	// Axis3D
	MoveInput = Value.Get<FVector>();


	// =========================================================
	// Camera Yaw 기준 방향
	// =========================================================

	const float CameraYaw =
		Controller->GetControlRotation().Yaw;

	const FRotator YawRotation(
		0.0f,
		CameraYaw,
		0.0f
	);


	const FVector ForwardDirection =
		FRotationMatrix(YawRotation)
		.GetUnitAxis(EAxis::X);

	const FVector RightDirection =
		FRotationMatrix(YawRotation)
		.GetUnitAxis(EAxis::Y);


	// =========================================================
	// WASD 이동
	// =========================================================

	FVector MoveDirection =
		ForwardDirection * MoveInput.X;

	MoveDirection +=
		RightDirection * MoveInput.Y;


	// =========================================================
	// Space / C
	// =========================================================

	MoveDirection.Z += MoveInput.Z;


	// =========================================================
	// 이동
	// =========================================================

	if (!MoveDirection.IsNearlyZero())
	{
		MoveDirection.Normalize();

		AddActorWorldOffset(
			MoveDirection *
			Speed *
			GetWorld()->GetDeltaSeconds()
		);
	}
}


// =========================================================
// Look
// =========================================================

void ADrone::Look(const FInputActionValue& Value)
{
	const FVector2D LookInput =
		Value.Get<FVector2D>();


	// Mouse X
	// → Camera Yaw
	// → Drone Yaw

	AddControllerYawInput(
		LookInput.X *
		LookSensitivity
	);


	// Mouse Y
	// → Camera Pitch만 변경

	AddControllerPitchInput(
		LookInput.Y *
		LookSensitivity
	);
}