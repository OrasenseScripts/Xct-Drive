#include "XCTDriveGameMode.h"
#include "XCTDriveVehiclePawn.h"

#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "UObject/ConstructorHelpers.h"

AXCTDriveGameMode::AXCTDriveGameMode()
{
    DefaultPawnClass = AXCTDriveVehiclePawn::StaticClass();
}

void AXCTDriveGameMode::BeginPlay()
{
    Super::BeginPlay();

    // Temporary greybox proving ground generated at runtime so the first
    // vehicle build has somewhere to drive before the real world is authored.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (!CubeMesh.Succeeded())
    {
        return;
    }

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    const auto SpawnBlock = [World, CubeMesh](const FVector& Location, const FVector& Scale)
    {
        AStaticMeshActor* Block = World->SpawnActor<AStaticMeshActor>(
            AStaticMeshActor::StaticClass(), FTransform(FRotator::ZeroRotator, Location, Scale));
        if (Block)
        {
            UStaticMeshComponent* MeshComponent = Block->GetStaticMeshComponent();
            MeshComponent->SetStaticMesh(CubeMesh.Object);
            MeshComponent->SetMobility(EComponentMobility::Static);
            MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
        }
    };

    // Four-kilometre square flat test surface.
    SpawnBlock(FVector(0.0f, 0.0f, -100.0f), FVector(200.0f, 200.0f, 1.0f));

    // Broad straight and crossing roads for initial steering/braking tests.
    SpawnBlock(FVector(0.0f, 0.0f, 2.0f), FVector(150.0f, 8.0f, 0.025f));
    SpawnBlock(FVector(0.0f, 0.0f, 2.5f), FVector(8.0f, 150.0f, 0.025f));

    // Simple blockout buildings around the test-road grid.
    const FVector BuildingLocations[] = {
        FVector(1800, 1300, 180), FVector(1800, 1900, 260),
        FVector(-1800, 1300, 220), FVector(-1800, 1900, 140),
        FVector(1300, -1800, 300), FVector(1900, -1800, 190),
        FVector(-1300, -1800, 240), FVector(-1900, -1800, 320),
        FVector(2600, 500, 210), FVector(-2600, -500, 280),
        FVector(500, 2600, 160), FVector(-500, -2600, 240)
    };

    const FVector BuildingScales[] = {
        FVector(9, 8, 18), FVector(12, 9, 26),
        FVector(10, 8, 22), FVector(8, 7, 14),
        FVector(8, 11, 30), FVector(10, 8, 19),
        FVector(9, 10, 24), FVector(12, 9, 32),
        FVector(14, 10, 21), FVector(10, 12, 28),
        FVector(12, 8, 16), FVector(9, 10, 24)
    };

    for (int32 Index = 0; Index < UE_ARRAY_COUNT(BuildingLocations); ++Index)
    {
        SpawnBlock(BuildingLocations[Index], BuildingScales[Index]);
    }
}