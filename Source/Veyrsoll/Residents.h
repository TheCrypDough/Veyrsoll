#pragma once
#include "Bench.h"

namespace DisplayArt {
// A resident consists of an articulated figure, a fitted face surface and a
// small personal clock. The workroom can move the whole rig as one object.
struct FaceFit {
    Paint Stock=Master;
    TArray<V> Neutral;
    TArray<UV> Map;
    TArray<int32> Outline;
    void Apply(Maker& B);
    void Expression(UProceduralMeshComponent& Mesh,double Blink,double Word,double Smile) const;
};
struct Census {
    TMap<int,FaceFit> Faces;
    TArray<int32> Triangles;
    bool Read();
};
struct Bone {
    AActor* Part=nullptr;
    V At=V::ZeroVector;
    FRotator Turn=FRotator::ZeroRotator;
    void Join(Maker& B,AActor* Parent,V P,FRotator R=FRotator::ZeroRotator);
    void Move(double Pitch=0,double Yaw=0,double Roll=0,V Delta=V::ZeroVector) const;
};
struct Loop {
    double Height,Depth,Width,Back=0,Side=0;
    double Gather=0;
};
void Cut(Maker& B,std::initializer_list<Loop> Rows,C Tint,int Tile=0,int Pleats=8,int Sides=28,
         Paint Stock=Cloth,V Base=V::ZeroVector);
void TailoredGlove(Maker& B,V Wrist,double S,bool Holding);
struct Citizen {
    int Id=0;
    double Size=1,Seed=0,Watch=0,Tilt=0,Gait=0,NextBlink=0,LastBlink=-3,TalkUntil=-1,Weight=0;
    double NextSkin=0,LastUpdate=0,Lean=0;
    bool Working=false,Walking=false;
    V Anchor=V::ZeroVector,End=V::ZeroVector;
    double Speed=0,Heading=0;
    FRotator FacePlayer=FRotator::ZeroRotator;
    AActor* Root=nullptr;
    FaceFit* Fit=nullptr;
    Bone Body,Neck,Face,Skull,Thigh[2],Shin[2],Arm[2],Forearm[2],Foot[2];
    bool Goblin()const;
    bool Elf()const;
    bool Slender()const;
    void Dress(Maker& B,Census& People);
    void Features(Maker& B,Census& People);
    void Perform(double Age,double Delta,V Listener,bool Full=false);
    void Place(V Where,double Direction);
    V Eyes() const;
};
const TCHAR* CallName(int Id);
const TCHAR* History(int Id);
}
struct FVillage {
    DisplayArt::Census People;
    TSharedPtr<struct FMaskhouse> House;
    TSharedPtr<struct FRealm> Realm;
    TSharedPtr<struct FConversation> Conversation;
    TSharedPtr<struct FBelow> Below;
    TArray<DisplayArt::Citizen> Cast;
    int Near=-1;
    DisplayArt::Citizen* Find(int Id);
    DisplayArt::Citizen& Add(AWinterWalk& World,int Id,FVector P,double Facing);
    void Open(AWinterWalk& World);
    void Think(AWinterWalk& World,float Delta,FVector Guest);
    bool Speak(AWinterWalk& World,int Choice);
};
