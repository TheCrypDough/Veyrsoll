#pragma once

#include "Winter.h"
#include "ProceduralMeshComponent.h"
#include "Engine/World.h"
#include "Engine/PointLight.h"
#include "Components/PointLightComponent.h"
#include "Components/BoxComponent.h"
#include "Materials/MaterialInterface.h"

// Units elsewhere in the game are centimetres at village scale. Build a batch per
// moving assembly or neighbourhood so that windows and bulbs share draw calls.
namespace DisplayArt {
using V = FVector;
using C = FLinearColor;
using UV = FVector2D;
const V X(1,0,0), Y(0,1,0), Z(0,0,1);
const C Oak(.115f,.044f,.021f), Iron(.029f,.04f,.055f), Pine(.02f,.125,.093f),
    Brass(.68f,.321f,.078f), Ruby(.38f,.016f,.018f), Ivory(.78f,.69f,.47f),
    Frost(.84f,.91f,1), Ice(.24f,.42f,.58f), Honey(1,.421f,.094f), Coal(.013f,.016f,.024f), Aqua(.18f,.81f,1);
enum Paint {Plain, Timber, Shop, Bulb, Room, Needles, Alloy, Powder, Setts, Master, Sitter, Local, Hair, Cloth, Wash, Mask, Paints};

// Real game actors and editor proxies use the same source of geometry. Proxies
// never enter the level package, the undo buffer, a PIE duplicate or a save.
template<class T=AActor> T* Stamp(UWorld* World,V P=V::ZeroVector,FRotator Angle=FRotator::ZeroRotator) {
    FActorSpawnParameters Args;
    Args.SpawnCollisionHandlingOverride=ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    Args.ObjectFlags=RF_Transient|RF_DuplicateTransient|RF_TextExportTransient;
#if WITH_EDITOR
    const bool Editor=World->WorldType==EWorldType::Editor;
    if(Editor){
        Args.bTemporaryEditorActor=true;
        Args.bHideFromSceneOutliner=true;
        Args.bCreateActorPackage=false;
    }
#endif
    T* Item=World->SpawnActor<T>(P,Angle,Args);
#if WITH_EDITOR
    if(Editor&&Item){
        // The proxies are already transient. Marking them editor-only
        // also hides them from Game View and high resolution screenshots.
        Item->Tags.AddUnique(TEXT("DhorvessPreview"));
    }
#endif
    return Item;
}
struct Section {
    TArray<V> Points, Normals;
    TArray<int32> Indices;
    TArray<UV> Tex;
    TArray<C> Colors;
    TArray<FProcMeshTangent> Tangents;
};
struct Maker {
    Section Sections[Paints];
    FRandomStream Dice{8702};
    UWorld* World;
    AActor* Group=nullptr;
    void Bind(AActor* Item){
        if(Group&&Item)Item->AttachToActor(Group,FAttachmentTransformRules::KeepRelativeTransform);
    }
    UMaterialInterface* Mats[Paints];
    explicit Maker(UWorld* W, AWinterWalk* Walk)
        : World(W), Mats{Walk->Surface,Walk->Detail,Walk->Lantern,Walk->Glow,Walk->Sky,Walk->Spruce,Walk->Metal,Walk->Drift,Walk->Road,
            Walk->Principals,Walk->Sitters,Walk->Neighbours,Walk->Locks,Walk->Weave,Walk->Pigments,Walk->China} {}
    double Range(double A,double B){return Dice.FRandRange(float(A),float(B));}

    void Panel(V A,V B,V D,V E,C Tint,Paint Which=Plain,int Tile=0) {
        Section& S=Sections[Which];
        const V Tangent=(B-A).GetSafeNormal();
        const V Normal=(Tangent^(E-A)).GetSafeNormal();
        const int32 I=S.Points.Num();
        S.Points.Append({A,B,D,E});
        S.Indices.Append({I,I+2,I+1});
        if(!D.Equals(E,.0001)) S.Indices.Append({I,I+3,I+2});
        const bool Atlas=Which==Timber||Which==Shop||Which==Alloy||Which==Powder||Which==Setts||Which==Cloth||Which==Wash||Which==Mask;
        const double W=Atlas?.5:1.;
        const UV Origin(W*(Tile%2)+.003,W*(Tile/2)+.003);
        const double Span=W-.006;
        S.Tex.Append({Origin,Origin+UV(Span,0),Origin+UV(Span,Span),Origin+UV(0,Span)});
        for(int j=0;j<4;++j){
            S.Normals.Add(Normal);S.Tangents.Add(FProcMeshTangent(Tangent,false));S.Colors.Add(Tint);
        }
    }
    // Override just the last quad's UVs, for continuous detail across a bend.
    void LastUV(Paint Which,UV A,UV B,UV D,UV E){
        auto& Points=Sections[Which].Tex;
        const int n=Points.Num();
        Points[n-4]=A;Points[n-3]=B;Points[n-2]=D;Points[n-1]=E;
    }
    void Card(V P,V U,V Down,C Tint,Paint Which=Plain,int Tile=0){
        Panel(P-U-Down,P+U-Down,P+U+Down,P-U+Down,Tint,Which,Tile);
    }
    void Block(V P,V A,V B,V H,C Tint,Paint Which=Plain,int Tile=0) {
        if(Which==Plain && Tint==Brass){Which=Alloy;Tile=2;Tint=C(.995f,.94f,.91f);}
        else if(Which==Plain && Tint==Pine){Which=Setts;Tile=2;Tint=Frost;}
        else if(Which==Plain && Tint==Iron){Which=Setts;Tile=3;Tint=Frost;}
        else if(Which==Plain && Tint==Frost){Which=Powder;Tile=1;}
        else if(Which==Plain && Tint==Oak){Which=Timber;Tile=1;Tint=C(.78f,.69f,.58f);}
        // A cross B points up. The front on the -A side faces towards -A.
        Card(P-A,B,-H,Tint,Which,Tile); Card(P+A,-B,-H,Tint,Which,Tile);
        Card(P-B,-A,-H,Tint,Which,Tile); Card(P+B,A,-H,Tint,Which,Tile);
        Card(P+H,B,-A,Tint,Which,Tile); Card(P-H,B,A,Tint,Which,Tile);
    }
    void Box(V P,double L,double W,double H,C Tint,Paint Which=Plain,int Tile=0){
        Block(P,X*(L*.5),Y*(W*.5),Z*(H*.5),Tint,Which,Tile);
    }
    void Rod(V A,V B,double R,double End,C Tint,int N=8,Paint Which=Plain){
        int Tile=0;
        if(Which==Plain&&Tint==Brass){Which=Alloy;Tile=2;Tint=Ivory;}
        if(Which==Plain&&Tint==Iron){Which=Setts;Tile=3;Tint=Frost;}
        V Axis=(B-A).GetSafeNormal();
        V U=(Axis^(FMath::Abs(Axis.Z)<.9?Z:X)).GetSafeNormal(), Side=Axis^U;
        V Last=U;
        for(int j=1;j<=N;j++){
            double angle=2*PI*j/N;
            V Next=U*FMath::Cos(angle)+Side*FMath::Sin(angle);
            Panel(A+Next*R,B+Next*End,B+Last*End,A+Last*R,Tint,Which,Tile);
            Last=Next;
        }
    }
    void Bead(V P,double R,C Tint,Paint Which=Bulb){
        for(int j=0;j<4;j++){
            V A=(j==0?X:j==1?Y:j==2?-X:-Y)*R;
            V B=Z^A;
            Panel(P+B,P+Z*R,P+A,P+A,Tint,Which);
            Panel(P+A,P-Z*R,P+B,P+B,Tint,Which);
        }
    }
    void Line(V A,V B,double R,C Tint){Rod(A,B,R,R,Tint,6);}
    void Circle(V P,V U,V Side,double R,double Tube,C Tint,int Count=32){
        V Last=P+U*R;
        for(int j=1;j<=Count;j++){
            double angle=2*PI*j/Count;
            V Q=P+(U*FMath::Cos(angle)+Side*FMath::Sin(angle))*R;
            Line(Last,Q,Tube,Tint);Last=Q;
        }
    }
    void Lamp(V P,float Power,float Reach,C Colour=Honey){
        auto* L=Stamp<APointLight>(World,P);
        auto* E=CastChecked<UPointLightComponent>(L->GetLightComponent());
        E->SetMobility(EComponentMobility::Movable);
        E->SetCastShadows(false);
        E->SetLightColor(Colour,false);
        E->SetIntensity(Power);
        E->SetAttenuationRadius(Reach);
        E->SetSourceRadius(15);
        E->SetVolumetricScatteringIntensity(.37f);
        Bind(L);
    }
    AActor* Bake(V Location=V::ZeroVector,bool Shadows=true){
        auto* Parent=Stamp(World);
        auto* M=NewObject<UProceduralMeshComponent>(Parent);
        Parent->SetRootComponent(M);
        M->SetMobility(EComponentMobility::Movable);
        M->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        M->SetCastShadow(Shadows);
        M->RegisterComponent();
        Parent->SetActorLocation(Location);
        for(int i=0;i<Paints;i++){
            auto& S=Sections[i];
            if(S.Points.IsEmpty())continue;
            M->CreateMeshSection_LinearColor(i,S.Points,S.Indices,S.Normals,S.Tex,S.Colors,S.Tangents,false,false);
            M->SetMaterial(i,Mats[i]);
            S=Section();
        }
        Bind(Parent);
        return Parent;
    }
    void Stop(V P,V Radius){
        if(!World->IsGameWorld())return;
        auto* A=Stamp(World);
        auto* B=NewObject<UBoxComponent>(A);
        A->SetRootComponent(B);B->InitBoxExtent(Radius);B->SetCollisionProfileName(TEXT("BlockAll"));
        B->SetMobility(EComponentMobility::Movable);
        B->SetWorldLocation(P); B->RegisterComponent(); Bind(A);
    }
    void Strand(V A,V B,double Slack,int Count,bool Leaf=false){
        V Prev=A;
        for(int i=1;i<=Count;i++){
            const double F=double(i)/Count;
            V Q=A+(B-A)*F-Z*(4*Slack*F*(1-F));
            Line(Prev,Q,Leaf?5:.72,Leaf?Pine:Iron);
            if(Leaf){
                for(int k=0;k<5;k++){
                    V D(Range(-9,9),Range(-9,9),Range(-12,8));
                    Rod(Q,Q+D,4,.3,Pine*Range(.39,1.33),4);
                }
                if(i%6==0)Bead(Q-Z*9,5,Ruby,Plain);
            }
            Bead(Q-Z*(Leaf?7:4),Leaf?2.4:3.1,i%5?Honey:Ivory);
            Prev=Q;
        }
    }
    void Standard(V P){
        Rod(P,P+Z*232,7,3.6,Iron,12);
        for(double h:{0.,12.,21.,195.,203.,224.,227.,263.})Rod(P+Z*h,P+Z*(h+4),h<22?14:10,h<22?13:10,Brass);
        Rod(P+Z*225,P+Z*267,11,18,Honey,6,Bulb);
        for(int j=0;j<6;j++){
            V R=X*FMath::Cos(j*PI/3)+Y*FMath::Sin(j*PI/3);
            Line(P+Z*225+R*12,P+Z*268+R*19,1.7,Iron);
        }
        Rod(P+Z*267,P+Z*288,25,4,Iron);
        Rod(P+Z*271,P+Z*292,23,3,Frost);
        Bead(P+Z*294,4,Brass,Plain);
        Lamp(P+Z*244,3700,550);
    }
    void Sprig(V Start,V End,V Spread,double Sag,C Tint);
    void Fir(V P,double H,bool Festive=false);
    void Paving(double Left,double Right);
    void Snowbank(V P,V Along,double Half,double Depth,double Height);
    void FarePress();
    void Globe(V P,double R,C Tint,Paint Which=Plain,int Tile=0,int Segments=12);
    void Shopfront(V P,V Axis,double Width,int Style);
    void Crossing();
    void Belfry(V P);
    void Locomotive();
    void Workshop();
    void Letter(V P,V U,V Up,double H,const FString& Text,C Colour,Paint Which);
};
}
