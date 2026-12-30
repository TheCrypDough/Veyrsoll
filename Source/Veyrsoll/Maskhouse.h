#pragma once
#include "Residents.h"

// The house, child furniture, faceplate, owner and collisions remain attached
// to a single pivot at the front threshold. A carried building is never copied.
struct FMaskhouse {
    enum Site {Irvaskel=0, Lower=1, Upper=2, Custody=3};
    enum Action {None,InspectBench,Permission,Collect,PutDown,Treatment,Complete,AtDoor,Offer,Gauge,Guide,HomeSign};
    static FVector Plot(int Where);
    static const TCHAR* Address(int Where);
    AActor *House=nullptr,*Coats[2]={},*Doors[2]={},*Faceplate=nullptr,*Gloves=nullptr,*Parcel=nullptr;
    AActor *Mat=nullptr,*Sample=nullptr,*WorkLamp=nullptr,*Permit=nullptr;
    TArray<AActor*> Solids;
    double Open[2]={0,0};
    int SiteId=0,Style=0,Target=-1,Painted=-1,Buyer=0;
    FTransform ViewCarry=FTransform::Identity;
    double LookOverlap=0;
    bool Carrying=false,InTransit=false,CanHelp=false,Miniature=false;
    double Picked=0,Ready=0,Landing=-1,Size=1.;
    FVector From=FVector::ZeroVector;
    FTransform Last=FTransform::Identity;
    DisplayArt::Citizen* Resident=nullptr;
    Action Active=None;
    bool Occupied(FVector Where,int ParcelId,int Reach=0) const;
    void Build(AWinterWalk& W,FVillage& Town);
    void Landscape(DisplayArt::Maker& B);
    void Layout(DisplayArt::Maker& B);
    void Decorate(DisplayArt::Maker& B,bool Local);
    void Interior(DisplayArt::Maker& B);
    void Handwork(DisplayArt::Maker& B);
    void Seat(int To);
    void Refinish(int Look);
    void Recall(AWinterWalk& W);
    void Fold(bool Lifted);
    void Think(AWinterWalk& W,float Delta,FVector P);
    bool Use(AWinterWalk& W,int Choice);
    void Label(AWinterWalk& W,const FString& Text,Action Take);
};
namespace DisplayArt {
void Porcelain(Maker& B,V At,V Right,V Up,double Height,int Style);
void Layers(AActor* A,bool Visible);
}
