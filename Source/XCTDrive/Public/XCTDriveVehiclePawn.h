#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "XCTDriveVehiclePawn.generated.h"

class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;

/**
 * First playable handling prototype. Uses a physics-simulated chassis and
 * placeholder wheel meshes; this is a foundation for later tyre/suspension
 * simulation, not the final calibrated vehicle model.
 */
UCLASS()
class XCTDRIVE_API AXCTDriveVehiclePawn : public APawn
{
    GENERATED_BODY()

public:
    AXCTDriveVehiclePawn();

    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category="Vehicle")
    TObjectPtr<UStaticMeshComponent> Chassis;

    UPROPERTY(VisibleAnywhere, Category="Vehicle")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Vehicle")
    TObjectPtr<UCameraComponent> ChaseCamera;

    UPROPERTY(VisibleAnywhere, Category="Vehicle")
    TArray<TObjectPtr<UStaticMeshComponent>> WheelVisuals;

    UPROPERTY(EditAnywhere, Category="Vehicle|Handling")
    float EngineForce = 800000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Handling")
    float BrakeForce = 1200000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Handling")
    float SteeringTorque = 20000000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Handling")
    float MaximumSpeedKmh = 240.0f;

    float ThrottleInput = 0.0f;
    float BrakeInput = 0.0f;
    float SteeringInput = 0.0f;

    void SetThrottle(float Value);
    void SetBrake(float Value);
    void SetSteering(float Value);
    void HandbrakePressed();
    void HandbrakeReleased();
    void ResetVehicle();

    bool bHandbrake = false;
};