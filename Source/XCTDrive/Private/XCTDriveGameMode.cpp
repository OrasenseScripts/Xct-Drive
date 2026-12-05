#include "XCTDriveGameMode.h"
#include "XCTDriveVehiclePawn.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/UObjectGlobals.h"

AXCTDriveGameMode::AXCTDriveGameMode()
{
    DefaultPawnClass = AXCTDriveVehiclePawn::StaticClass();
}

void AXCTDriveGameMode::BeginPlay()
{
    Super::BeginPlay();

    // Temporary greybox proving ground generated at runtime so the first
    // vehicle build has somewhere to drive before the real world is authored.
    UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(
        nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    UWorld* World = GetWorld();

    if (!CubeMesh || !World)
    {
        return;
    }

    const auto SpawnBlock = [World, CubeMesh](const FVector& Location, const FVector& Scale)
    {
        const FTransform Transform(FRotator::ZeroRotator, Location, Scale);
        AStaticMeshActor* Block = World->SpawnActor<AStaticMeshActor>(Transform);
        if (Block)
        {
            UStaticMeshComponent* MeshComponent = Block->GetStaticMeshComponent();
            MeshComponent->SetStaticMesh(CubeMesh);
            MeshComponent->SetMobility(EComponentMobility::Static);
            MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
        }
    };

    // Four-kilometre square flat test surface.
    SpawnBlock(FVector(0.0f, 0.0f, -100.0f), FVector(4000.0f, 4000.0f, 1.0f));

    // Broad straight and crossing roads for initial steering/braking tests.
    SpawnBlock(FVector(0.0f, 0.0f, 2.0f), FVector(150.0f, 8.0f, 0.025f));
    SpawnBlock(FVector(0.0f, 0.0f, 2.5f), FVector(8.0f, 150.0f, 0.025f));

    // Simple blockout buildings around the test-road grid.
    const FVector BuildingLocations[] = {
        FVector(1800, 1300, 900), FVector(1800, 1900, 1300),
        FVector(-1800, 1300, 1100), FVector(-1800, 1900, 700),
        FVector(1300, -1800, 1500), FVector(1900, -1800, 950),
        FVector(-1300, -1800, 1200), FVector(-1900, -1800, 1600),
        FVector(2600, 500, 1050), FVector(-2600, -500, 1400),
        FVector(500, 2600, 800), FVector(-500, -2600, 1200)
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

    // Supply a usable spawn point when testing in an otherwise empty level.
    TArray<AActor*> ExistingStarts;
    UGameplayStatics::GetAllActorsOfClass(World, APlayerStart::StaticClass(), ExistingStarts);
    if (ExistingStarts.IsEmpty())
    {
        World->SpawnActor<APlayerStart>(
            APlayerStart::StaticClass(),
            FTransform(FRotator::ZeroRotator, FVector(0.0f, 0.0f, 250.0f)));
    }
}