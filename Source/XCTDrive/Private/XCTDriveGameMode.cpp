#include "XCTDriveGameMode.h"
#include "XCTDriveVehiclePawn.h"

AXCTDriveGameMode::AXCTDriveGameMode()
{
    DefaultPawnClass = AXCTDriveVehiclePawn::StaticClass();
}