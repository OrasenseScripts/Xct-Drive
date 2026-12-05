#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "XCTDriveGameMode.generated.h"

UCLASS()
class XCTDRIVE_API AXCTDriveGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AXCTDriveGameMode();

protected:
    virtual void BeginPlay() override;
};