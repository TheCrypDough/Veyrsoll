#include "Winter.h"
#include "Residents.h"
#include "Maskhouse.h"
#include "Bench.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerInput.h"
#include "Camera/CameraComponent.h"
#include "Camera/CameraActor.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Veyrsoll, "Veyrsoll");
namespace {
constexpr auto Chapter=TEXT("Dhorvess_First_Snow");
constexpr float SamplePeriod=.05f;
}

AWinterWalk::AWinterWalk(){
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.bStartWithTickEnabled=true;
    DefaultPawnClass=AWinterGuest::StaticClass();
    HUDClass=AWinterLetter::StaticClass();
}
AWinterGuest::AWinterGuest(){
    PrimaryActorTick.bCanEverTick=true;
    GetCapsuleComponent()->InitCapsuleSize(31,87);
    Lens=CreateDefaultSubobject<UCameraComponent>(TEXT("Eyes"));
    Lens->SetupAttachment(GetCapsuleComponent());
    Lens->SetRelativeLocation(FVector(-2,0,73));
    Lens->bUsePawnControlRotation=true;
    Lens->SetFieldOfView(79);
    auto* M=GetCharacterMovement();
    M->MaxWalkSpeed=355;
    M->MaxAcceleration=1680;
    M->BrakingDecelerationWalking=1320;
    M->GravityScale=1.37f;
    M->JumpZVelocity=443;
    M->AirControl=.33f;
}
void AWinterGuest::BeginPlay(){
    Super::BeginPlay();
    SetActorLocation(FVector(-277,4,96),false,nullptr,ETeleportType::TeleportPhysics);
    if(auto* P=Cast<APlayerController>(GetController())){
        P->SetControlRotation(FRotator(4.3,0,0));

    }
}
void AWinterWalk::BeginPlay(){
    Super::BeginPlay();
    bCheckingInput=FParse::Param(FCommandLine::Get(),TEXT("TestControls"));
    bFitting=FParse::Param(FCommandLine::Get(),TEXT("TestPortraits"));
    bCarryTest=FParse::Param(FCommandLine::Get(),TEXT("TestCarry"));
    Testing=bCarryTest||bFitting||bCheckingInput||FParse::Param(FCommandLine::Get(),TEXT("TestWalk"));
    if(!Testing && UGameplayStatics::DoesSaveGameExist(Chapter,0)){
        Notebook=Cast<UWinterMemory>(UGameplayStatics::LoadGameFromSlot(Chapter,0));
    }
    if(!Notebook)Notebook=CastChecked<UWinterMemory>(UGameplayStatics::CreateSaveGameObject(UWinterMemory::StaticClass()));
    BuildStreet();
    StartSound();
    Refresh();
    UE_LOG(LogTemp,Display,TEXT("VEYS_WALK_START paper=%d fate=%d"),Notebook->Marks,Notebook->Ending);
}
void AWinterGuest::Tick(float Delta){
    Super::Tick(Delta);
    auto* PC=Cast<APlayerController>(GetController());
    auto* W=GetWorld()->GetAuthGameMode<AWinterWalk>();
    if(!PC||!W||!W->Notebook||!IsLocallyControlled())return;
    if((W->Testing&&!W->bCheckingInput)||!PC->PlayerInput)return;
    if(!bInputStarted){
        bInputStarted=true;
        PC->SetInputMode(FInputModeGameOnly());
        PC->SetShowMouseCursor(false);
    }
    if(PC->WasInputKeyJustPressed(EKeys::M))W->ToggleSound();
    if(PC->WasInputKeyJustPressed(EKeys::H))W->bGuide=!W->bGuide;
    if(PC->WasInputKeyJustPressed(EKeys::Escape)||PC->WasInputKeyJustPressed(EKeys::P)){
        if(W->Wide)W->SetView(false);
        else if(W->Inspect)W->Inspect=false;
        else W->bPauseMenu=!W->bPauseMenu;
        return;
    }
    if(W->bPauseMenu){
        if(PC->WasInputKeyJustPressed(EKeys::Q))PC->ConsoleCommand(TEXT("quit"));
        if(PC->WasInputKeyJustPressed(EKeys::Left))W->Sensitivity=FMath::Max(.25f,W->Sensitivity-.125f);
        if(PC->WasInputKeyJustPressed(EKeys::Right))W->Sensitivity=FMath::Min(3.f,W->Sensitivity+.125f);
        if(PC->WasInputKeyJustPressed(EKeys::I))W->bInvertLook=!W->bInvertLook;
        if(PC->WasInputKeyJustPressed(EKeys::B))W->bHeadMotion=!W->bHeadMotion;
        if(PC->WasInputKeyJustPressed(EKeys::N))W->RestartJourney();
        return;
    }
    if(PC->WasInputKeyJustPressed(EKeys::Tab))W->SetView(!W->Wide);
    if(W->Wide)return;
    if(PC->WasInputKeyJustPressed(EKeys::F)&&W->Village&&W->Village->House)W->Village->House->Use(*W,6);
    if(PC->WasInputKeyJustPressed(EKeys::One))W->Interact(1);
    else if(PC->WasInputKeyJustPressed(EKeys::Two))W->Interact(2);
    else if(PC->WasInputKeyJustPressed(EKeys::E))W->Interact();
    if(W->Inspect)return;
    if(PC->WasInputKeyJustPressed(EKeys::R))W->Split();
    if(PC->WasInputKeyJustPressed(EKeys::SpaceBar))Jump();
    if(PC->WasInputKeyJustReleased(EKeys::SpaceBar))StopJumping();
    const float DX=PC->PlayerInput->GetRawKeyValue(EKeys::MouseX);
    const float DY=PC->PlayerInput->GetRawKeyValue(EKeys::MouseY);
    auto Key=[&](FKey K){return PC->IsInputKeyDown(K)?1.f:0.f;};
    const bool Watching=PC->IsInputKeyDown(EKeys::RightMouseButton);
    const float Sensitivity=(Watching?.054f:.128f)*W->Sensitivity;
    const float Turn=Key(EKeys::Right)-Key(EKeys::Left);
    const float Pitch=Key(EKeys::Up)-Key(EKeys::Down);
    FRotator Aim=PC->GetControlRotation().GetNormalized();
    Aim.Yaw+=DX*Sensitivity+Delta*Turn*98.f;
    Aim.Pitch=FMath::Clamp(Aim.Pitch+DY*Sensitivity*(W->bInvertLook?-1.f:1.f)+Pitch*Delta*86.,-72.,79.);
    Aim.Roll=0;
    PC->SetControlRotation(Aim);
    const float North=Key(EKeys::W)-Key(EKeys::S);
    const float East=Key(EKeys::D)-Key(EKeys::A);
    const bool Hurrying=PC->IsInputKeyDown(EKeys::LeftShift)&&North>.1f&&!Watching;
    GetCharacterMovement()->MaxWalkSpeed=Watching?165:Hurrying?612:359;
    AddMovementInput(GetActorForwardVector(),North);
    AddMovementInput(GetActorRightVector(),East);
    const float Speed=GetVelocity().Size2D();
    Pace=FMath::FInterpTo(Pace,GetCharacterMovement()->IsMovingOnGround()?Speed/400.f:0.f,Delta,10);
    Steps+=Delta*Speed/111.f;
    Lens->SetFieldOfView(FMath::FInterpTo(Lens->FieldOfView, Watching?42.f:Hurrying?84.f:79.f,Delta,9));
    Lens->SetRelativeLocation(!W->bHeadMotion?FVector(1,0,73):FVector(1,FMath::Sin(Steps*PI)*.62*Pace,
        73+FMath::Sin(Steps*2*PI)*.91*Pace+FMath::Sin(W->Time*1.81)*.21));
}
void AWinterWalk::SetView(bool Overview){
    auto* PC=GetWorld()->GetFirstPlayerController();
    if(!PC||!PC->GetPawn()||!Lookout)return;
    Wide=Overview;
    if(Wide)Inspect=false;
    PC->SetViewTargetWithBlend(Wide?Lookout.Get():PC->GetPawn(),1.29f,VTBlend_EaseInOut,2.6f);
}

void AWinterWalk::Line(const FString& Words,float Duration){
    Caption=Words;
    Until=Time+Duration;
}
void AWinterWalk::Refresh(){
    if(!Notebook||!Portal)return;
    Portal->SetActorHiddenInGame(Notebook->Marks&1);
}
void AWinterWalk::WriteBook(){
    Refresh();
    if(Testing||Restoring)return;
    if(!UGameplayStatics::SaveGameToSlot(Notebook,Chapter,0))Line(TEXT("Couldn't save this visit. The train is still yours tonight."),6);
}
void AWinterWalk::RestartJourney(){
    // A replay uses another notebook. It cannot overwrite the first journey.
    Restoring=true;
    Notebook=CastChecked<UWinterMemory>(UGameplayStatics::CreateSaveGameObject(UWinterMemory::StaticClass()));
    if(Village&&Village->House)Village->House->Recall(*this);
    bPauseMenu=Inspect=bPaired=Wide=false;
    Started=-1;
    Trail.Reset();
    Replay.Reset();
    if(Twin)Twin->SetActorHiddenInGame(true);
    if(auto* PC=GetWorld()->GetFirstPlayerController()){
        if(APawn* Guest=PC->GetPawn())Guest->SetActorLocation(FVector(-277,4,96),false,nullptr,ETeleportType::TeleportPhysics);
        PC->SetControlRotation(FRotator(4.3,0,0));
    }
    Refresh();
    Line(TEXT("A second telling. Your first journey will stay in the book."),4);
}
void AWinterWalk::Interact(int Choice){
    if(Wide||!Notebook)return;
    if(Inspect){
        Inspect=false;
        if(Choice==1||Choice==2){
            Notebook->Ending=Choice;
            Started=Time;
            if(Choice==1)PlayCue(TEXT("Departure"),.81f);
            else PlayCue(TEXT("ShadowSwell"),.78f,.62f);
            Line(Choice==1?TEXT("The shadow boards. For the first time in years, the train has a passenger."):
                TEXT("You tear both tickets. Under the platform, a thousand windows open."),7.f);
            WriteBook();
        }
        return;
    }
    if(Village&&Village->Speak(*this,Choice))return;
    if(Focus==0){
        if(!(Notebook->Marks&1)){
            Notebook->Marks|=1;
            PlayCue(TEXT("HandPress"),.82f);
            DialTime=Time;
            Line(TEXT("Two fares. The second ticket has your name and yesterday's date."),5);
            WriteBook();
        } else Line(TEXT("On the back, in your handwriting, two words. Bring both."));
    }else if(Focus==1){
        if(!(Notebook->Marks&1)){Line(TEXT("Something under the bridge taps twice. The red fare press is behind you."));return;}
        if(!(Notebook->Marks&2)){
            Notebook->Marks|=2;
            Line(TEXT("Look down. Your footsteps are trying to catch up. Press R to let them."),6);
            WriteBook();
            Split();
        } else Split();
    }else if(Focus==2){
        if(!(Notebook->Marks&2)){Line(TEXT("Read the marks on the footbridge first.")); return;}
        if(!bPaired&&!(Notebook->Marks&4)){
            Line(TEXT("Stand on a circle. Press R to leave your shadow there, then run to the other."),5);
            return;
        }
        Inspect=true;
    } else Line(Hint,2.5f);
}

// A cast holds the last position for a heartbeat before retracing the route.
void AWinterWalk::Split(){
    if(!(Notebook->Marks&2)){ Line(TEXT("Your shadow still hasn't crossed the bridge."));return; }
    if(Inspect||Wide)return;
    Replay=Trail;
    if(auto* Guest=UGameplayStatics::GetPlayerPawn(this,0))Replay.Add(Guest->GetActorLocation());
    if(Replay.IsEmpty())return;
    ReplayAt=Time;
    PlayCue(TEXT("ShadowSwell"),.5f);
    Twin->SetActorHiddenInGame(false);
    Twin->SetActorLocation(Replay.Last());
}
void AWinterWalk::Echo(float Delta){
    auto* Guest=UGameplayStatics::GetPlayerPawn(this,0);
    if(!Guest||!Twin)return;
    const FVector Pos=Guest->GetActorLocation();
    if(Time>SampleAt){
        SampleAt=Time+SamplePeriod;
        if(Trail.Num()>=111)Trail.RemoveAt(0);
        Trail.Add(Pos);
    }
    auto Seal=[](FVector P){
        if(FMath::Abs(P.Z-90)>44)return 0;
        for(int S:{-1,1})if(FVector::Dist2D(P,FVector(3235,S*205,0))<90)return S;
        return 0;
    };
    const int Own=Seal(Pos);
    int Other=0;
    if(!Replay.IsEmpty()){
        const float Age=Time-ReplayAt;
        const float Cursor=FMath::Max(0.f,(Age-2.65f)/SamplePeriod);
        const int Index=Replay.Num()-1-FMath::FloorToInt(Cursor);
        if(Index>=0){
            FVector Target=FMath::Lerp(Replay[Index],Replay[FMath::Max(0,Index-1)],FMath::Frac(Cursor));
            Twin->SetActorLocation(Target);
            Other=Seal(Target);
        } else {
            Replay.Reset();
            Twin->SetActorHiddenInGame(true);
        }
    }
    if(Own && Other==-Own && !(Notebook->Marks&4)){
        Notebook->Marks|=4;
        bPaired=true;
        PlayCue(TEXT("ShadowSwell"),.62f,1.28f);
        Line(TEXT("Two passengers, one pulse. The carriage door opens for one of you."),5);
        WriteBook();
    }
    for(int k=0;k<Seals.Num();k++){
        const int S=k?1:-1;
        Seals[k]->SetActorHiddenInGame(!(Notebook->Marks&4)&&S!=Own&&S!=Other);
    }
}

void AWinterWalk::Tick(float Delta){
    Super::Tick(Delta);
    if(!Notebook||!Train||!Snow)return;
    Time+=Delta;
    auto* Guest=UGameplayStatics::GetPlayerPawn(this,0);
    if(!Guest)return;
    const FVector P=Guest->GetActorLocation();
    Focus=FVector::Dist2D(P,FVector(255,-151,0))<255?0:
        (P.X>1250&&P.X<2070&&FMath::Abs(P.Y)<311)?1:
        (P.X>2880&&P.X<3550&&FMath::Abs(P.Y)<462)?2:-1;
    const int Steps=Notebook->Marks;
    if(MinuteHand){
        const float Elapsed=FMath::Clamp((Time-DialTime)/1.34f,0.f,1.f);
        const float T=Elapsed*Elapsed*(3.f-2.f*Elapsed);
        const float Target=(Steps&1)?1070.f*T+10.f:6.f*FMath::FloorToFloat(Time);
        HandTurn=FMath::FInterpTo(HandTurn,Target,Delta,21.f);
        MinuteHand->SetActorRotation(FRotator(0,0,-HandTurn));
    }
    if(Focus==0)Hint=Steps&1?TEXT("E   Read the ticket"):TEXT("E   Take the two tickets");
    else if(Focus==1)Hint=Steps&2?TEXT("R   Call your shadow"):TEXT("E   Listen beneath the boards");
    else if(Focus==2 && Steps&4)Hint=TEXT("E   Decide who boards");
    else if(!(Steps&1)){
        Hint=Notebook->Order?TEXT("Find the red fare press across from Qassurek"):
            Notebook->Moves?TEXT("Walk into Qassurek in the gardens on the far bank"):
            TEXT("Visit the mask shop on the right or take a fare on the left");
    }
    else if(!(Steps&2))Hint=TEXT("Cross the bridge and listen at its centre");
    else if(!(Steps&4))Hint=Focus==2?TEXT("Stand on a ring, press R, then run to the other"):TEXT("Find the two brass rings at the train");
    else Hint=TEXT("Return to the station");
    const double Shift=FMath::Fmod(Time*55.,1120.);
    Snow->SetActorLocation(FVector(39*FMath::Sin(Time*.47),31*FMath::Sin(Time*.18),-Shift));
    Echo(Delta);
    SoundTick(Delta);
    const double Since=Started>=0?Time-Started:0.;
    double Distance=0;
    if(Notebook->Ending==1){
        Distance=Started<0?8800.:FMath::Min(8800.,40.*Since*Since);
    }
    Train->SetActorLocation(FVector(3850,Distance,6));
    if(Wide){
        const double A=.48+Time*.049;
        FVector Centre(1630,0,143);
        FVector Location=Centre+FVector(-5110*FMath::Cos(A),-5110*FMath::Sin(A),3110);
        Lookout->SetActorLocationAndRotation(Location,(Centre-Location).Rotation());
    }
    if(Village)Village->Think(*this,Delta,P);
    if(bCarryTest)CheckCarry();
    else if(bFitting)CheckFitting();
    else if(bCheckingInput)CheckInput();
    else if(Testing)CheckWalk();
}
