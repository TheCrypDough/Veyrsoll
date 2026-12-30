#include "Winter.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UnrealClient.h"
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
        case 2: Capture(TEXT("Fare"));Interact();break;
        case 3: PC->SetControlRotation(FRotator(6,0,0));if(Go(FVector(1656,0,0))){Interact();Ready=Time+.55f;Shot++;}break;
        case 4: Capture(TEXT("Crossing"));break;
        case 5: if(Go(FVector(2470,0,0))){PC->SetControlRotation(FRotator(9,21,0));Ready=Time+.6f;Shot++;}break;
        case 6: Capture(TEXT("Tree"));break;
        case 7: if(Go(FVector(3235,-205,0))){PC->SetControlRotation(FRotator(-19,90,0));Ready=Time+.7f;Shot++;}break;
        case 8: Split();Shot++;break;
        case 9: if(Go(FVector(3235,205,0))){PC->SetControlRotation(FRotator(-7,-91,0));Ready=Time+.55f;Shot++;}break;
        case 10: Capture(TEXT("Twin"));PC->SetControlRotation(FRotator(6,-12,0));break;
        case 11: Capture(TEXT("Depot"));Interact();break;
        case 12: Capture(TEXT("Answer"));Interact(FParse::Param(FCommandLine::Get(),TEXT("LampRoute"))?2:1);break;
        case 13: SetView(true);Ready=Time+2.f;Shot++;break;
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
