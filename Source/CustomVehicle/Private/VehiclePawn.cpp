#include "VehiclePawn.h"
#include "Camera/CameraComponent.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "Components/InputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"

AVehiclePawn::AVehiclePawn()
{
    UChaosWheeledVehicleMovementComponent* Movement = CastChecked<UChaosWheeledVehicleMovementComponent>(GetVehicleMovement());

    // Torque Curve
    Movement->EngineSetup.MaxTorque = 500.0f;
    Movement->EngineSetup.MaxRPM = 5730.0f;
    auto TorqueCurve = Movement->EngineSetup.TorqueCurve.GetRichCurve();
    TorqueCurve->Reset();
    TorqueCurve->AddKey(0.0f, 400.0f);
    TorqueCurve->AddKey(1890.0f, 500.0f);
    TorqueCurve->AddKey(5730.0f, 400.0f);

    // Steering Curve
    auto SteeringCurve = Movement->SteeringSetup.SteeringCurve.GetRichCurve();
    SteeringCurve->Reset();
    SteeringCurve->AddKey(0.0f, 1.0f);
    SteeringCurve->AddKey(40.0f, 0.7f);
    SteeringCurve->AddKey(120.0f, 0.6f);

    // Differential
    Movement->DifferentialSetup.DifferentialType = EVehicleDifferential::AllWheelDrive;
    Movement->DifferentialSetup.FrontRearSplit = 0.65f;

    // Gearbox
    Movement->TransmissionSetup.bUseAutomaticGears = true;
    Movement->TransmissionSetup.GearChangeTime = 0.15f;

    // Create Spring Arm for the Camera
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(GetMesh());
    SpringArm->TargetArmLength = 250.0f;
    SpringArm->bUsePawnControlRotation = true;

    // Create Camera
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("ChaseCamera"));
    Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
    Camera->FieldOfView = 90.0f;
}

void AVehiclePawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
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
    AddControllerPitchInput(Value);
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
