#include "VehiclePawn.h"
#include "Camera/CameraComponent.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/InputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

#include <Engine/Engine.h>


AVehiclePawn::AVehiclePawn()
{
    UChaosWheeledVehicleMovementComponent* Movement = CastChecked<UChaosWheeledVehicleMovementComponent>(GetVehicleMovement());

    // Gearbox
    Movement->TransmissionSetup.bUseAutomaticGears = true;
    Movement->TransmissionSetup.GearChangeTime = 0.15f;

    // Create Spring Arm for the Camera
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(GetMesh());
    SpringArm->TargetArmLength = 250.0f;

    // Create Camera
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("ChaseCamera"));
    Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
    Camera->FieldOfView = 90.0f;
}

void AVehiclePawn::BeginPlay()
{
    Super::BeginPlay();
}

void AVehiclePawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    UChaosWheeledVehicleMovementComponent* Movement = CastChecked<UChaosWheeledVehicleMovementComponent>(GetVehicleMovement());

    FVector TextLocation = GetActorLocation() + FVector(0, 0, 250);
    FString TextString = FString::Printf(TEXT("Speed: %.1f km/h | Gear: %d | RPM: %.0f"),
        Movement->GetForwardSpeed() * 0.036f,
        Movement->GetCurrentGear(),
        Movement->GetEngineRotationSpeed());

    DrawDebugString(GetWorld(), TextLocation, TextString, nullptr, FColor::Green, 0.0f, true);
}

void AVehiclePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AVehiclePawn::ApplyThrottle);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AVehiclePawn::ApplySteering);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AVehiclePawn::LookUp);
    PlayerInputComponent->BindAxis(TEXT("LookRight"), this, &AVehiclePawn::Turn);
    PlayerInputComponent->BindAction(TEXT("Handbrake"), IE_Pressed, this, &AVehiclePawn::OnBrakePressed);
    PlayerInputComponent->BindAction(TEXT("Handbrake"), IE_Released, this, &AVehiclePawn::OnBrakeReleased);
}

void AVehiclePawn::ApplyThrottle(float Value)
{
    GetVehicleMovement()->SetThrottleInput(FMath::Max(Value, 0.0f));
    GetVehicleMovement()->SetBrakeInput(FMath::Max(-Value, 0.0f));
}

void AVehiclePawn::ApplySteering(float Value)
{
    GetVehicleMovement()->SetSteeringInput(Value);
}

void AVehiclePawn::LookUp(float Value)
{
    //AddControllerPitchInput(Value);
}

void AVehiclePawn::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void AVehiclePawn::OnBrakePressed()
{
    GetVehicleMovement()->SetHandbrakeInput(true);
}

void AVehiclePawn::OnBrakeReleased()
{
    GetVehicleMovement()->SetHandbrakeInput(false);
}
