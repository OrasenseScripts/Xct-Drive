#include "XCTDriveVehiclePawn.h"

#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/PlayerController.h"

AXCTDriveVehiclePawn::AXCTDriveVehiclePawn()
{
    PrimaryActorTick.bCanEverTick = true;

    Chassis = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Chassis"));
    SetRootComponent(Chassis);
    Chassis->SetCollisionProfileName(TEXT("PhysicsActor"));
    Chassis->SetSimulatePhysics(true);
    Chassis->SetEnableGravity(true);
    Chassis->SetLinearDamping(0.08f);
    Chassis->SetAngularDamping(1.8f);
    Chassis->SetMassOverrideInKg(NAME_None, 1250.0f, true);
    Chassis->SetCenterOfMass(FVector(0.0f, 0.0f, -28.0f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));

    if (CubeMesh.Succeeded())
    {
        Chassis->SetStaticMesh(CubeMesh.Object);
        Chassis->SetRelativeScale3D(FVector(2.15f, 0.92f, 0.38f));
        Chassis->SetRelativeLocation(FVector(0.0f, 0.0f, 58.0f));
    }

    if (CylinderMesh.Succeeded())
    {
        const FVector WheelPositions[] = {
            FVector(145.0f, -83.0f, 35.0f),
            FVector(145.0f,  83.0f, 35.0f),
            FVector(-145.0f, -83.0f, 35.0f),
            FVector(-145.0f,  83.0f, 35.0f)
        };

        for (int32 Index = 0; Index < 4; ++Index)
        {
            UStaticMeshComponent* Wheel = CreateDefaultSubobject<UStaticMeshComponent>(
                *FString::Printf(TEXT("WheelVisual_%d"), Index));
            Wheel->SetupAttachment(Chassis);
            Wheel->SetStaticMesh(CylinderMesh.Object);
            Wheel->SetRelativeLocation(WheelPositions[Index]);
            Wheel->SetRelativeRotation(FRotator(90.0f, 0.0f, 0.0f));
            Wheel->SetRelativeScale3D(FVector(0.34f, 0.13f, 0.34f));
            Wheel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Wheel->SetSimulatePhysics(false);
            WheelVisuals.Add(Wheel);
        }
    }

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(Chassis);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SocketOffset = FVector(0.0f, 0.0f, 175.0f);
    CameraBoom->SetRelativeRotation(FRotator(-10.0f, 0.0f, 0.0f));
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 5.0f;
    CameraBoom->bDoCollisionTest = true;

    ChaseCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ChaseCamera"));
    ChaseCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

    AutoPossessPlayer = EAutoReceiveInput::Player0;
}

void AXCTDriveVehiclePawn::BeginPlay()
{
    Super::BeginPlay();
}

void AXCTDriveVehiclePawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!Chassis || !Chassis->IsSimulatingPhysics())
    {
        return;
    }

    const FVector Velocity = Chassis->GetPhysicsLinearVelocity();
    const float SpeedMps = Velocity.Size() / 100.0f;
    const float SpeedKmh = SpeedMps * 3.6f;
    const float SpeedLimitMps = MaximumSpeedKmh / 3.6f;

    if (ThrottleInput > 0.0f && SpeedMps < SpeedLimitMps)
    {
        Chassis->AddForce(GetActorForwardVector() * EngineForce * ThrottleInput);
    }

    if (BrakeInput > 0.0f && SpeedMps > 5.0f)
    {
        Chassis->AddForce(-Velocity.GetSafeNormal() * BrakeForce * BrakeInput);
    }

    const float SteeringAuthority = FMath::Clamp(SpeedMps / 8.0f, 0.15f, 1.0f);
    const float HandbrakeScale = bHandbrake ? 0.55f : 1.0f;
    Chassis->AddTorqueInRadians(
        FVector(0.0f, 0.0f, 1.0f) * SteeringTorque * SteeringInput *
        SteeringAuthority * HandbrakeScale);

    if (bHandbrake)
    {
        const FVector HorizontalVelocity(Velocity.X, Velocity.Y, 0.0f);
        Chassis->AddForce(-HorizontalVelocity.GetSafeNormal() *
            FMath::Min(HorizontalVelocity.Size() * 900.0f, 50000.0f));
    }

    const float WheelSpinDegrees = (SpeedMps * DeltaSeconds / 35.0f) * 57.2958f;
    for (int32 Index = 0; Index < WheelVisuals.Num(); ++Index)
    {
        if (WheelVisuals[Index])
        {
            const float Direction = Index < 2 ? 1.0f : 1.0f;
            WheelVisuals[Index]->AddLocalRotation(FRotator(WheelSpinDegrees * Direction, 0.0f, 0.0f));
        }
    }
}

void AXCTDriveVehiclePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("XCT_Throttle"), this, &AXCTDriveVehiclePawn::SetThrottle);
    PlayerInputComponent->BindAxis(TEXT("XCT_Brake"), this, &AXCTDriveVehiclePawn::SetBrake);
    PlayerInputComponent->BindAxis(TEXT("XCT_Steering"), this, &AXCTDriveVehiclePawn::SetSteering);
    PlayerInputComponent->BindAction(TEXT("XCT_Handbrake"), IE_Pressed, this, &AXCTDriveVehiclePawn::HandbrakePressed);
    PlayerInputComponent->BindAction(TEXT("XCT_Handbrake"), IE_Released, this, &AXCTDriveVehiclePawn::HandbrakeReleased);
    PlayerInputComponent->BindAction(TEXT("XCT_Reset"), IE_Pressed, this, &AXCTDriveVehiclePawn::ResetVehicle);
}

void AXCTDriveVehiclePawn::SetThrottle(float Value)
{
    ThrottleInput = FMath::Clamp(Value, 0.0f, 1.0f);
}

void AXCTDriveVehiclePawn::SetBrake(float Value)
{
    BrakeInput = FMath::Clamp(Value, 0.0f, 1.0f);
}

void AXCTDriveVehiclePawn::SetSteering(float Value)
{
    SteeringInput = FMath::Clamp(Value, -1.0f, 1.0f);
}

void AXCTDriveVehiclePawn::HandbrakePressed()
{
    bHandbrake = true;
}

void AXCTDriveVehiclePawn::HandbrakeReleased()
{
    bHandbrake = false;
}

void AXCTDriveVehiclePawn::ResetVehicle()
{
    if (Chassis)
    {
        Chassis->SetPhysicsLinearVelocity(FVector::ZeroVector);
        Chassis->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
        Chassis->SetWorldLocation(GetActorLocation() + FVector(0.0f, 0.0f, 120.0f));
        Chassis->SetWorldRotation(FRotator(0.0f, GetActorRotation().Yaw, 0.0f));
        Chassis->WakeAllRigidBodies();
    }
}