#include "Winter.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UnrealClient.h"
#include "InputKeyEventArgs.h"
#include "GameFramework/PlayerInput.h"
#include "Camera/CameraComponent.h"
#include "Misc/Paths.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "HAL/PlatformMisc.h"

// Run only in a dedicated test process. Walk with the same collision and movement
// components as a player. No teleports, paid services or writes to the player slot.
void AWinterWalk::CheckWalk(){
    auto* PC=GetWorld()->GetFirstPlayerController();
    auto* Hero=PC?Cast<AWinterGuest>(PC->GetPawn()):nullptr;
    auto End=[&](bool Good){
        UE_LOG(LogTemp,Display,TEXT("VEYS_WALK_TEST %s step=%d marks=%d route=%d"),Good?TEXT("PASS"):TEXT("FAIL"),Shot,Notebook->Marks,Notebook->Ending);
        FPlatformMisc::RequestExitWithStatus(false,Good?0:9);
    };
    if(!Hero||Time>64.f){End(false);return;}
    if(Time<Ready)return;
    FVector Here=Hero->GetActorLocation();
    auto Go=[&](FVector Point){
        auto D=(Point-Here).GetSafeNormal2D();
        bool Moving=FVector::Dist2D(Point,Here)>36.;
        if(Moving)Hero->AddMovementInput(D,1,true);
        return !Moving;
    };
    auto Capture=[&](const TCHAR* Key){
        const FString Name=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Screenshots")/(FString(Key)+TEXT(".png")));
        FScreenshotRequest::RequestScreenshot(Name,false,false);
        UE_LOG(LogTemp,Display,TEXT("VEYS_FRAME %s %s"),Key,*Here.ToString());
        Ready=Time+.62f;
        Shot++;
    };
    switch(Shot){
        case 0: if(Time>4)Capture(TEXT("Arrival"));break;
        case 1: if(Go(FVector(125,-87,0))){PC->SetControlRotation(FRotator(-11,-22,0));Ready=Time+.7f;Shot++;}break;
        case 2: Capture(TEXT("Fare"));break;
        case 3: if(!(Notebook->Marks&1))Interact(); PC->SetControlRotation(FRotator(6,0,0));if(Go(FVector(1656,0,0))){Interact();Ready=Time+.55f;Shot++;}break;
        case 4: Capture(TEXT("Crossing"));break;
        case 5: if(Go(FVector(2470,0,0))){PC->SetControlRotation(FRotator(9,21,0));Ready=Time+.6f;Shot++;}break;
        case 6: Capture(TEXT("Tree"));break;
        case 7: if(Go(FVector(3235,-205,0))){PC->SetControlRotation(FRotator(-19,90,0));Ready=Time+.7f;Shot++;}break;
        case 8: Split();Shot++;break;
        case 9: if(Go(FVector(3235,205,0))){PC->SetControlRotation(FRotator(-7,-91,0));Ready=Time+.55f;Shot++;}break;
        case 10: Capture(TEXT("Twin"));break;
        case 11: PC->SetControlRotation(FRotator(6,-21,0));Capture(TEXT("Depot"));break;
        case 12: Interact();Capture(TEXT("Answer"));break;
        case 13: Interact(FParse::Param(FCommandLine::Get(),TEXT("LampRoute"))?2:1); SetView(true);Ready=Time+2.f;Shot++;break;
        case 14: Capture(TEXT("High"));break;
        case 15: {
            TArray<uint8> Bytes;
            bool Saved=UGameplayStatics::SaveGameToMemory(Notebook,Bytes);
            auto* Result=Saved?Cast<UWinterMemory>(UGameplayStatics::LoadGameFromMemory(Bytes)):nullptr;
            End(Result&&Result->Marks==7&&Result->Ending>0&&Surface&&Detail&&Glow&&Lantern&&Sky);
            break;
        }
    }
}

// Feed events through UPlayerInput. A move-to script cannot reveal a bad mouse
// scale, a swallowed key, a broken focus mode or the wrong menu priority.
void AWinterWalk::CheckInput(){
    auto* PC=GetWorld()->GetFirstPlayerController();
    auto* Hero=PC?Cast<AWinterGuest>(PC->GetPawn()):nullptr;
    if(!Hero||!PC->PlayerInput||Time<Ready)return;
    const auto Rot=PC->GetControlRotation().GetNormalized();
    const auto Pos=Hero->GetActorLocation();
    auto End=[&](bool Good){
        UE_LOG(LogTemp,Display,TEXT("VEYS_INPUT_TEST %s phase=%d yaw=%.2f pitch=%.2f pos=%s paper=%d"),
            Good?TEXT("PASS"):TEXT("FAIL"),Shot,Rot.Yaw,Rot.Pitch,*Pos.ToString(),Notebook->Marks);
        FPlatformMisc::RequestExitWithStatus(false,Good?0:11);
    };
    if(Time>21){End(false);return;}
    auto Send=[&](FKey Key,EInputEvent State,float Value=1.f){
        auto Event=FInputKeyEventArgs::CreateSimulated(Key,State,Value,1);
        PC->PlayerInput->InputKey(Event);
    };
    auto Go=[&](float Delay){Ready=Time+Delay;Shot++;};
    switch(Shot){
    case 0: if(Time>2){Send(EKeys::MouseX,IE_Axis,500);Send(EKeys::MouseY,IE_Axis,-100);Go(.22f);}break;
    case 1:
        if(FMath::Abs(Rot.Yaw-64.)>1.||FMath::Abs(Rot.Pitch+8.5)>1.){End(false);return;}
        Send(EKeys::MouseX,IE_Axis,-500);
        Send(EKeys::MouseY,IE_Axis,100);
        Go(.15f);break;
    case 2:
        if(FMath::Abs(Rot.Yaw)>.5){End(false);return;}
        Send(EKeys::W,IE_Pressed);
        Go(.08f);break;
    case 3: if(Pos.X>132){Send(EKeys::W,IE_Released,0);Go(.42f);}break;
    case 4:
        if(Focus!=0){End(false);return;}
        Send(EKeys::E,IE_Pressed);
        Go(.13f);break;
    case 5:
        if(Notebook->Marks!=1){End(false);return;}
        Send(EKeys::E,IE_Released,0);Send(EKeys::RightMouseButton,IE_Pressed);Go(.5f);break;
    case 6:
        if(Hero->Lens->FieldOfView>46){End(false);return;}
        Send(EKeys::RightMouseButton,IE_Released,0);Send(EKeys::Tab,IE_Pressed);Go(1.44f);break;
    case 7:
        if(!Wide){End(false);return;}
        Send(EKeys::Tab,IE_Released,0);Go(.14f);break;
    case 8: Send(EKeys::Tab,IE_Pressed);Go(1.45f);break;
    case 9: End(!Wide&&Hero->Lens->FieldOfView>76);break;
    }
}
