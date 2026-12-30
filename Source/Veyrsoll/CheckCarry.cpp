#include "Maskhouse.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "UnrealClient.h"
#include "Misc/Paths.h"
#include "HAL/PlatformMisc.h"

// Collision walk through both exteriors using the public actions. Stops on the
// first unexpected action or obstruction, preserving a screenshot at that point.
void AWinterWalk::CheckCarry(){
    using V=FVector;
    auto* PC=GetWorld()->GetFirstPlayerController();
    auto* Hero=PC?Cast<AWinterGuest>(PC->GetPawn()):nullptr;
    if(!Hero||!Village||!Village->House||Time<Ready||Time<2.56f)return;
    auto& Shop=*Village->House;
    auto& Booklet=*Notebook;
    const auto Here=Hero->GetActorLocation();
    auto Log=[&](const TCHAR* What){
        UE_LOG(LogTemp,Display,TEXT("VEYS_LIFT %s stage=%d pos=%s action=%d home=%d hand=%d marks=%d style=%d moves=%d completed=%d"),
            What,Shot,*Here.ToString(),int(Shop.Active),Shop.SiteId,int(Shop.Carrying),Booklet.Listening,Shop.Style,Booklet.Moves,Booklet.Order);
    };
    auto Image=[&](const TCHAR* Name){
        const FString Path=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Screenshots")/(FString(Name)+TEXT(".png")));
        FScreenshotRequest::RequestScreenshot(Path,false,false);
    };
    auto Fail=[&](){
        Log(TEXT("FAIL"));
        UE_LOG(LogTemp,Display,TEXT("VEYS_LIFT hint %s"),*Hint);
        Image(TEXT("LiftFailed"));
        Shot=-1;Ready=Time+.55f;
    };
    if(Shot<0){FPlatformMisc::RequestExitWithStatus(false,34);return;}
    enum Event {Travel,Turn,Press,Frame,Check};
    struct Beat {Event Act;V Data;const TCHAR* Title;};
    TArray<Beat> Path;
    auto Go=[&](V Goal){Path.Add({Travel,Goal,TEXT("walking")});};
    auto Look=[&](double Pitch,double Yaw,double Fov=79.){Path.Add({Turn,V(Pitch,Yaw,Fov),TEXT("look")});};
    auto See=[&](const TCHAR* Title){Path.Add({Frame,V::ZeroVector,Title});};
    auto Use=[&](int Act,int Key=0,double Delay=.34){Path.Add({Press,V(Act,Key,Delay),TEXT("use")});};
    auto Valid=[&](int Site,int Status,int Paint){Path.Add({Check,V(Site,Status,Paint),TEXT("verify")});};
    using M=FMaskhouse;
    V A=M::Plot(0),D=M::Plot(1);
    auto Stair=[&](V P,bool Up){
        const V Steps[]={{0,76,90},{202,76,90},{202,559,365},{-39,559,365},{-57,359,365}};
        for(int i=0;i<5;i++)Go(P+Steps[Up?i:4-i]);
    };
    Go(V(428,-55,90));Look(23,105,101);See(TEXT("Irvaskel"));Go(A+V(0,-157,90));
    Stair(A,true);Look(-9,-90,64.);See(TEXT("Workroom"));
    Look(-17,-90,44);See(TEXT("Moth"));
    Use(M::InspectBench);
    Look(-.8,-88,21.);See(TEXT("Yssavet"));
    Use(M::Permission);
    Stair(A,false);Go(A+V(0,-188,90));Look(9,90);
    Use(M::Collect,0,1.46);
    Valid(0,-1,0);Look(-7,0);See(TEXT("Lift"));
    Go(V(1001,42,90));Go(V(1662,0,90));
    Look(0,0);See(TEXT("Carry"));Use(M::PutDown);Valid(0,-1,0);
    See(TEXT("Protected"));
    Go(V(2348,0,90));Look(21,90);See(TEXT("Garden"));
    Go(D+V(0,-232,90));Look(-6,90);See(TEXT("Mark"));Use(M::PutDown,0,.82);
    Valid(1,0,0);Go(D+V(0,-708,90));Look(17,90,94);See(TEXT("Before"));
    Stair(D,true);Look(-8,-90,54);See(TEXT("SameBench"));Use(M::InspectBench);
    Stair(D,false);Go(D+V(0,-204,90));Look(4,90);Use(M::Treatment,6,.33);
    Go(D+V(0,-708,90));Look(17,90,94);See(TEXT("After"));Valid(1,0,1);
    Stair(D,true);Look(-11,-90);See(TEXT("WashBench"));Stair(D,false);
    Go(D+V(-26,508,90));Go(D+V(-26,731,90));Look(8,-90);See(TEXT("Backdoor"));
    Go(D+V(-26,507,90));Go(D+V(-2,281,90));Go(D+V(-157,288,90));
    Look(-18,-90,62);Use(M::Complete);See(TEXT("Fitted"));Use(-1);Valid(1,1,1);
    Go(D+V(0,275,90));Go(D+V(0,-196,90));Look(12,90);Use(M::Treatment,6);
    Valid(1,1,0);Use(M::Treatment,6);Use(M::Treatment,0,1.3);
    Go(V(2350,0,90));Go(V(1661,0,90));Look(2,180);See(TEXT("Homeward"));
    Go(V(1019,30,90));Go(V(305,146,90));Look(10,90);Use(M::PutDown);Valid(0,1,1);
    if(Shot>=Path.Num()){
        TArray<uint8> Bytes;
        const bool Saved=UGameplayStatics::SaveGameToMemory(Notebook,Bytes);
        auto* Read=Saved?Cast<UWinterMemory>(UGameplayStatics::LoadGameFromMemory(Bytes)):nullptr;
        bool Ok=Read&&Read->Moves==2&&Read->Address==0&&Read->Order==1&&Read->Finish==1;
        Log(Ok?TEXT("PASS"):TEXT("FAIL_SAVE"));
        FPlatformMisc::RequestExitWithStatus(false,Ok?0:34);
        return;
    }
    const auto& Step=Path[Shot];
    auto Next=[&](float Delay){
        Log(Step.Title);
        Shot++;Ready=Time+Delay;Cooling=Time;
    };
    if(Shot&&Time>Cooling+9.6f){Fail();return;}
    if(Time>143.f){Fail();return;}
    const V D1=Step.Data;
    if(Step.Act==Travel){
        auto Dir=D1-Here;
        const double Dst=Dir.Size2D();
        if(Dst>9.7){
            Hero->GetCharacterMovement()->MaxWalkSpeed=float(FMath::Clamp(Dst*4.4,67.,355.));
            Hero->AddMovementInput(Dir.GetSafeNormal2D(),1,true);
            PC->SetControlRotation(FRotator(0,Dir.Rotation().Yaw,0));
            Hero->Lens->SetFieldOfView(79);
        }else if(FMath::Abs(Here.Z-D1.Z)<32.)Next(.12f);
    }else if(Step.Act==Turn){
        PC->SetControlRotation(FRotator(D1.X,D1.Y,0));Hero->Lens->SetFieldOfView(float(D1.Z));Next(.43f);
    }else if(Step.Act==Frame){
        Image(Step.Title);Next(.26f);
    }else if(Step.Act==Press){
        if(D1.X>=0&&int(Shop.Active)!=int(D1.X)){Fail();return;}
        if(D1.Y==6)Shop.Use(*this,6);else Interact();
        Next(float(D1.Z));
    }else{
        auto* Person=Village->Find(27);
        const bool Holds=D1.Y<0;
        bool Correct=Shop.Carrying==Holds&&Shop.SiteId==int(D1.X)&&Shop.Style==int(D1.Z)
            &&(Holds||Booklet.Order==int(D1.Y))&&Person==Shop.Resident&&Person->Root->GetAttachParentActor()==Shop.House;
        if(!Correct){Fail();return;}
        Next(.13f);
    }
}
