#include "Winter.h"
#include "Modules/ModuleManager.h"
IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Veyrsoll, "Veyrsoll");
AWinterWalk::AWinterWalk(){ DefaultPawnClass=AWinterGuest::StaticClass(); HUDClass=AWinterLetter::StaticClass(); }
AWinterGuest::AWinterGuest(){}
void AWinterWalk::BeginPlay(){Super::BeginPlay();}
void AWinterGuest::BeginPlay(){Super::BeginPlay();}
void AWinterWalk::Tick(float Delta){Super::Tick(Delta);}
void AWinterGuest::Tick(float Delta){Super::Tick(Delta);}
void AWinterLetter::DrawHUD(){Super::DrawHUD();}
