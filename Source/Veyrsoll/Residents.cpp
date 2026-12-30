#include "Residents.h"
#include "Maskhouse.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "Camera/CameraComponent.h"
#include "UnrealClient.h"
#include "Misc/Paths.h"
#include "HAL/PlatformMisc.h"
namespace DisplayArt {
struct Life {const TCHAR *Name,*Job,*Saying;};
constexpr Life Locals[]={
    {TEXT("Ochrevyn"),TEXT("Keeper"),TEXT("If you hear your name inside a parcel, wait for it to finish.")},
    {TEXT("Silevra"),TEXT("Surveyor"),TEXT("The far bank has room for a shop. I need to know if the cart can turn.")},
    {TEXT("Uttik"),TEXT("Wick grower"),TEXT("Never trim a wick below its roots. Half the table goes dark.")},
    {TEXT("Osseli"),TEXT("Tea seller"),TEXT("I sell tea by the hour. Sit too long by the window and the weather changes in your cup.")},
    {TEXT("Nuvrin"),TEXT("Scout"),TEXT("I crossed the bridge in the fog. Something crossed directly under my boots.")},
    {TEXT("Taksil"),TEXT("Chimney diver"),TEXT("All the chimneys exhaled together just now. The big room must be cold.")},
    {TEXT("Fessoura"),TEXT("Painter"),TEXT("Every time I paint the room, another window appears in the picture.")},
    {TEXT("Aghrit"),TEXT("Porter"),TEXT("We carried a whole house here once. Even the soup arrived hot.")},
    {TEXT("Ulsé"),TEXT("Snow tailor"),TEXT("I found a sleeve bigger than a river. There was a mountain of sugar in its pocket.")},
    {TEXT("Vilqis"),TEXT("Weather clerk"),TEXT("Snow lasts exactly as long as someone in the big room holds a box upside down.")},
    {TEXT("Drauvet"),TEXT("Parcel sorter"),TEXT("If you see a letter addressed to a table leg, I know precisely where to take it.")},
    {TEXT("Kithre"),TEXT("Runner"),TEXT("The conductor counts us twice. Once by name. Once by shadow.")},
    {TEXT("Chovril"),TEXT("River warden"),TEXT("The water curls the wrong way at night. Stand on the bridge and listen.")},
    {TEXT("Svivra"),TEXT("Roofer"),TEXT("My brother climbed through a crack in the sky. Three weeks later it rained his footprints.")},
    {TEXT("Aunso"),TEXT("Woodcarver"),TEXT("You can count the winters in the wood below us. There were thousands before the first snow.")},
    {TEXT("Tevvyn"),TEXT("Collector"),TEXT("I have seventy-one tiny doors. When I open the fifth, the fourth slams shut.")},
    {TEXT("Irsuq"),TEXT("Apprentice"),TEXT("Yssavet lets me make the masks that sleep. I am still learning how to wake them.")},
    {TEXT("Rezzhi"),TEXT("Sledwright"),TEXT("A ship needs water. My best sled just needs one downhill promise.")},
    {TEXT("Veysri"),TEXT("Archivist"),TEXT("Bring me a name with no one attached to it. I have a room full of people waiting.")},
    {TEXT("Urumet"),TEXT("Echo keeper"),TEXT("Upstairs your voice comes out of your mouth. Here it comes out of the walls first.")},
    {TEXT("Aqivo"),TEXT("Canal tender"),TEXT("When the upper river freezes, this whole city gets thirsty.")},
    {TEXT("Fryssi"),TEXT("Kiln nurse"),TEXT("Every citizen takes a turn sleeping in the kiln. It keeps the bricks warm.")},
    {TEXT("Azelq"),TEXT("Thread walker"),TEXT("We knotted the rope at every generation. We ran out of rope before we reached the floor.")},
    {TEXT("Ovvash"),TEXT("Clock surgeon"),TEXT("A working clock is dangerous down here. Our hours went missing once already.")},
    {TEXT("Shoava"),TEXT("First arrival"),TEXT("I left through the back of the moon. I came home through a hole in someone’s glove.")},
    {TEXT("Ovrannik"),TEXT("Conductor"),TEXT("The second ticket belongs to whoever is walking just behind you. Look down.")},
    {TEXT("Qithenne"),TEXT("Keeper"),TEXT("The people below tried to leave us a warning. We built a station on it.")},
    {TEXT("Yssavet"),TEXT("Mask maker"),TEXT("There are two tiny dents in this mask. I watched them appear as you blinked.")},
};
const TCHAR* CallName(int Id){return Id>=0&&Id<28?Locals[Id].Name:TEXT("Traveller");}
const TCHAR* History(int Id){return Id>=0&&Id<28?Locals[Id].Saying:TEXT("");}
}
DisplayArt::Citizen* FVillage::Find(int Id){
    return Cast.FindByPredicate([Id](auto& One){return One.Id==Id;});
}
DisplayArt::Citizen& FVillage::Add(AWinterWalk& World,int Id,FVector P,double Facing){
    DisplayArt::Maker B(World.GetWorld(),&World);
    auto& Person=Cast.AddDefaulted_GetRef();
    Person.Id=Id;
    Person.Dress(B,People);
    Person.Place(P,Facing);
    Person.Perform(.1,.01,FVector(-277,4,162),true);
    return Person;
}
void FVillage::Open(AWinterWalk& World){
    if(!People.Read()){
        UE_LOG(LogTemp,Error,TEXT("Unable to fit resident atlas"));
        return;
    }
    Cast.Reserve(32);
    House=MakeShared<FMaskhouse>();
    House->Build(World,*this);
    Add(World,25,FVector(3415,79,2),11);
    Add(World,1,FVector(2221,248,0),59);
    Add(World,2,FVector(688,-222,1),-79);
    Add(World,16,FVector(116,258,1),67);
    Add(World,3,FVector(-270,-247,0),-94);
    Add(World,13,FVector(3027,-322,1),-41);
    auto& N=Add(World,4,FVector(790,147,0),180);
    N.End=FVector(2861,147,0);N.Speed=109;
    auto& T=Add(World,8,FVector(-492,-248,0),180);
    T.End=FVector(119,-248,0);T.Speed=86;
    auto& A=Add(World,7,FVector(2671,-142,1),0);
    A.End=FVector(620,-142,1);A.Speed=98;
    UE_LOG(LogTemp,Display,TEXT("VEYS_CAST fits=%d on_street=%d"),People.Faces.Num(),Cast.Num());
}
void FVillage::Think(AWinterWalk& World,float Delta,FVector Guest){
    using namespace DisplayArt;
    auto* PC=World.GetWorld()->GetFirstPlayerController();
    if(!PC)return;
    auto Eye=Guest+Z*73;
    const V Aim=PC->GetControlRotation().Vector();
    Near=-1;
    double Best=.776;
    for(auto& One:Cast){
        if(!One.Root)continue;
        if(One.Id==27&&House->InTransit)continue;
        const double Age=World.Time;
        const V Origin=One.Root->GetActorLocation();
        const double D2=(Eye-One.Eyes()).SizeSquared();
        if(One.Speed>0&&!World.bFitting){
            const double WalkTime=V::Dist(One.Anchor,One.End)/One.Speed;
            const double Clock=FMath::Fmod(Age+One.Seed,2.*(WalkTime+4.));
            const bool Returning=Clock>=WalkTime+4.;
            const double Along=Returning?Clock-WalkTime-4.:Clock;
            const double Mix=FMath::Min(1.,Along/WalkTime);
            const V To=FMath::Lerp(One.Anchor,One.End,Returning?1.-Mix:Mix);
            const double Yaw=One.Heading+(Returning?180.:0.)+FMath::Clamp((Along-WalkTime-2.8)/1.1,0.,1.)*180.;
            One.Walking=Along<WalkTime;
            One.Gait+=FMath::Min(V::Dist(Origin,To),One.Speed*Delta)*PI/63.;
            One.Root->SetActorLocationAndRotation(To,FRotator(0,Yaw,0));
        }
        if(D2<1150.*1150.||One.Walking||World.bFitting){
            const double Dt=Age-One.LastUpdate;
            if(D2<418.*418.||Dt>(One.Walking?.027:.084)){
                One.Perform(Age,Dt,Eye,World.bFitting);
                One.LastUpdate=Age;
            }
        }
        if(D2>191.*191.)continue;
        const V Dir=One.Eyes()-Eye-Z*17;
        const double Score=V::DotProduct(Dir.GetSafeNormal(),Aim);
        if(Score>Best){
            FHitResult Hit;
            FCollisionQueryParams Params;
            Params.AddIgnoredActor(PC->GetPawn());
            if(!World.GetWorld()->LineTraceSingleByChannel(Hit,Eye,Eye+Dir,ECC_Visibility,Params)){
                Best=Score;Near=One.Id;
            }
        }
    }
    if(Near>=0&&!World.Inspect)World.Hint=FString::Printf(TEXT("E   Talk to %s    /    %s"),CallName(Near),Locals[Near].Job);
    if(House)House->Think(World,Delta,Guest);
}
bool FVillage::Speak(AWinterWalk& World,int Choice){
    if(House&&House->Use(World,Choice))return true;
    if(Near<0||Choice!=0)return false;
    auto* One=Find(Near);
    if(!One)return false;
    One->TalkUntil=World.Time+4.13;
    World.Notebook->Meetings.FindOrAdd(Near)++;
    World.WriteBook();
    World.Line(FString(DisplayArt::CallName(Near))+TEXT("    “")+DisplayArt::History(Near)+TEXT("”"),5.8f);
    return true;
}
void AWinterWalk::CheckFitting(){
    auto* PC=GetWorld()->GetFirstPlayerController();
    auto* Guest=PC?::Cast<AWinterGuest>(PC->GetPawn()):nullptr;
    if(!Guest||!Village||Time>30.f){
        FPlatformMisc::RequestExitWithStatus(false,18);
        return;
    }
    if(Time<Ready||Time<2.2)return;
    struct Look{int Id;double Setback,Side,Height,AimZ,Fov; const TCHAR* Name;};
    const Look Views[]={
        {27,89,0,155,155,26,TEXT("Maker")},
        {27,207,49,148,106,51,TEXT("Apron")},
        {27,78,-72,164,149,31,TEXT("Profile")},
        {25,90,13,173,168,29,TEXT("Ovrannik")},
        {1,108,0,161,151,31,TEXT("Surveyor")},
        {2,113,26,151,118,44,TEXT("Uttik")},
        {16,119,11,156,148,41,TEXT("Irsuq")},
        {27,0,0,0,0,79,TEXT("ArrivalCast")}
    };
    if(Shot>=int(UE_ARRAY_COUNT(Views))*2){
        UE_LOG(LogTemp,Display,TEXT("VEYS_FITTING_DONE views=%d"),Shot/2);
        FPlatformMisc::RequestExitWithStatus(false,0);
        return;
    }
    const auto& L=Views[Shot/2];
    auto* One=Village->Find(L.Id);
    if(!One)return;
    if(!(Shot%2)){
        bGuide=false;
        const auto T=One->Root->GetActorTransform();
        const auto Pos=T.GetLocation()+T.TransformVectorNoScale(FVector(-L.Setback,L.Side,L.Height));
        const auto Target=T.GetLocation()+FVector(0,0,L.AimZ);
        const auto Stand=L.Setback?Pos:FVector(-277,4,162);
        Guest->SetActorLocation(Stand-FVector(0,0,73),false,nullptr,ETeleportType::TeleportPhysics);
        Guest->Lens->SetRelativeLocation(FVector(1,0,L.Setback?L.Height-87.:73.));
        PC->SetControlRotation(L.Setback?(Target-Pos).Rotation():FRotator(4.3,0,0));
        Guest->Lens->SetFieldOfView(float(L.Fov));
        Ready=Time+.81f;
    }else{
        const FString Path=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/TEXT("Screenshots")/(FString(L.Name)+TEXT(".png")));
        FScreenshotRequest::RequestScreenshot(Path,false,false);
        UE_LOG(LogTemp,Display,TEXT("VEYS_FIT %s"),L.Name);
        Ready=Time+.28f;
    }
    ++Shot;
}
