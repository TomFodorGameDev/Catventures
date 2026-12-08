#include "CatMenuGameMode.h"
#include "CatMenuPlayerController.h"
#include "GameFramework/SpectatorPawn.h"
#include "GameFramework/HUD.h"

ACatMenuGameMode::ACatMenuGameMode()
{
    PlayerControllerClass = ACatMenuPlayerController::StaticClass();
    DefaultPawnClass = ASpectatorPawn::StaticClass();
    HUDClass = AHUD::StaticClass();
}
