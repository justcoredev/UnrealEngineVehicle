#include "CustomVehicleGameMode.h"
#include "VehiclePawn.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

ACustomVehicleGameMode::ACustomVehicleGameMode()
{
    PlayerControllerClass = APlayerController::StaticClass();
    DefaultPawnClass = AVehiclePawn::StaticClass();

    static ConstructorHelpers::FClassFinder<APawn> VehiclePawnBlueprint(TEXT("/Game/Blueprints/BP_VehiclePawn"));
    if (VehiclePawnBlueprint.Succeeded())
    {
        DefaultPawnClass = VehiclePawnBlueprint.Class;
    }
}
