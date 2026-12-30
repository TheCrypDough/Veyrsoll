#include "Bench.h"
#include "Residents.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"

void AWinterWalk::BuildStreet(){
    using namespace DisplayArt;
    auto Load=[&](const TCHAR* Path){
        auto* M=LoadObject<UMaterialInterface>(nullptr,Path);
        if(!M)UE_LOG(LogTemp,Error,TEXT("Missing display material %s"),Path);
        return M;
    };
    Surface=Load(TEXT("/Game/Display/Patina.Patina"));
    Detail=Load(TEXT("/Game/Display/Lacquer.Lacquer"));
    Lantern=Load(TEXT("/Game/Display/Leaded.Leaded"));
    Glow=Load(TEXT("/Game/Display/Filament.Filament"));
    Sky=Load(TEXT("/Game/Display/Beyond.Beyond"));
    Spruce=Load(TEXT("/Game/Display/Balsam.Balsam"));
    Metal=Load(TEXT("/Game/Display/Brasswork.Brasswork"));
    Drift=Load(TEXT("/Game/Display/Drifts.Drifts"));
    Road=Load(TEXT("/Game/Display/Pavement.Pavement"));
    Principals=Load(TEXT("/Game/Display/SkinPrincipals.SkinPrincipals"));
    Sitters=Load(TEXT("/Game/Display/SkinSitters.SkinSitters"));
    Neighbours=Load(TEXT("/Game/Display/SkinNeighbours.SkinNeighbours"));
    Locks=Load(TEXT("/Game/Display/Curls.Curls"));
    Weave=Load(TEXT("/Game/Display/Clothing.Clothing"));
    Pigments=Load(TEXT("/Game/Display/WashInks.WashInks"));
    China=Load(TEXT("/Game/Display/Porcelain.Porcelain"));
    auto* W=GetWorld();
    Maker B(W,this);
    B.Workshop();
    B.Bake(V::ZeroVector,false);
    auto Sun=[&](FRotator Turn,C Tint,float Power,bool Shadows){
        auto* L=Stamp<ADirectionalLight>(W);
        auto* D=CastChecked<UDirectionalLightComponent>(L->GetLightComponent());
        D->SetMobility(EComponentMobility::Movable);
        D->SetCastShadows(Shadows);
        D->SetForwardShadingPriority(Shadows?2:0);
        D->SetLightColor(Tint,false);
        D->SetIntensity(Power);
        D->SetDynamicShadowDistanceMovableLight(5100);
        D->SetVolumetricScatteringIntensity(.28f);
        L->SetActorRotation(Turn);
    };
    Sun(FRotator(-46,201,0),C(.51f,.69f,1),2.9f,true);
    Sun(FRotator(-31,37,0),C(.49f,.6f,1),.81f,false);
    auto* Fog=Stamp<AExponentialHeightFog>(W);
    auto* Haze=Fog->GetComponent();
    Haze->SetMobility(EComponentMobility::Movable);
    Haze->SetFogDensity(.012f);
    Haze->SetStartDistance(440.f);
    Haze->SetFogHeightFalloff(.029f);
    Haze->SetFogMaxOpacity(.39f);
    Haze->SetFogInscatteringColor(C(.069f,.115f,.203f));
    Haze->SetVolumetricFog(true);
    Haze->SetVolumetricFogDistance(5600);

    B.Box(V(1300,0,-228),7480,6810,232,Frost,Timber,1);
    for(int side:{-1,1}){
        B.Box(V(1300,3389*side,-181),7484,59,39,Brass);
        B.Box(V(1300,3389*side,-132),7484,68,14,Oak);
        B.Box(V(1300+3708*side,0,-181),59,6798,39,Brass);
    }
    B.Stop(V(1200,0,-71),V(3270,3250,71));
    // The walking plane is continuous across the joint lines.
    for(int i=0;i<2;i++){
        const double Left=i?2000:-2250,Right=i?4950:1312;
        const int Rows=11;
        const double Stride=(Right-Left)/Rows;
        for(int j=0;j<Rows;j++){
            const double x=Left+(j+.5)*Stride;
            for(int k=-7;k<=7;k++){
                const double YCentre=k*449;
                B.Box(V(x,YCentre,-61.35),Stride+.02,449.1,120,Frost, Powder,1);
            }
            B.Card(V(x,0,-.68),Y*311,-X*(Stride*.50002),Frost*.64f,Powder,1);
            if(i==0)for(int side:{-1,1}){
                B.Box(V(x,side*311,4),Stride,24,15,Iron);
                B.Box(V(x,side*311,13),Stride,23,5,Frost);
            }
        }
        B.Paving(Left,Right);
        B.Bake();
    }
    B.Crossing();
    B.Bake();

    for(int s:{-1,1}){
        for(int j=0;j<5;j++){
            const double Pos=-1630+j*645;
            if(s<0||j!=3)B.Shopfront(V(Pos,(j==4?459:417)*s,0),Y*s,629, j+(s<0?3:0));
            if(j>1)B.Standard(V(Pos-201,301*s,0));
            B.Fir(V(Pos+248,343*s,0),B.Range(219,359));
        }
        B.Bake();
        if(s<0)for(int j=0;j<2;j++) B.Shopfront(V(2350+644*j,944*s,0),Y*s,618,4+j+(s<0?1:3));
        if(s==1)for(int j=0;j<5;j++) B.Shopfront(V(4540,(j-2)*707,0),X,696,j+1);
        B.Bake();
        for(int j=0;j<18;j++){
            double x=B.Range(-2090,s<0?4250:1760);
            B.Fir(V(x,B.Range(1710,3100)*s,0),B.Range(291,980));
        }
        B.Bake();
    }
    for(double x:{-490.,408.,1149.}){
        B.Strand(V(x,-419,592),V(x+128,419,586),173,36);
        B.Strand(V(x+244,-419,484),V(x-123,419,489),118,42);
    }
    B.Belfry(V(3070,-601,0));
    B.Fir(V(3432,801,0),894,true);
    B.Stop(V(3432,801,180),V(95,95,195));
    for(int j=0;j<4;j++){
        B.Fir(V(1890-j*128,765+j*27,0),B.Range(230,359));
        B.Fir(V(2240+j*135,-856+j*63,0),B.Range(313,578));
    }
    B.Bake();
    B.FarePress();
    Portal=B.Bake();
    B.Line(-Z*2,Z*14.5,.59,Coal);
    B.Line(V(0,0,1),V(0,0,14.5),.28,Brass);
    B.Bead(Z*14.4,1.1,Aqua*.57f);
    B.Globe(V::ZeroVector,1.46,Ivory,Alloy,2,10);
    MinuteHand=B.Bake(V(235,-151,147.4));

    // Twin pressure plates, inset into the public platform.
    for(int s:{-1,1}){
        V P(3235,205*s,3);
        B.Rod(P-Z*3,P,94,90,Iron,36);
        for(int k=0;k<18;k++){
            double a=2*PI*k/18;
            V D=X*FMath::Cos(a)+Y*FMath::Sin(a);
            B.Panel(P+D*84,P+D*83+(Z^D)*15,P+(Z^D)*15,P,Iron);
        }
        B.Circle(P+Z,X,Y,92,4,Brass,44);
        B.Circle(P+Z*2,X,Y,81,1.6,Ice,40);
        for(int j=0;j<8;j++){
            double a=2*PI*j/8;
            B.Bead(P+(X*FMath::Cos(a)+Y*FMath::Sin(a))*82+Z*5,3,Aqua);
        }
        B.Standard(V(3440,s*424,0));
    }
    B.Letter(V(3476,0,371),Y,Z,32,TEXT("D H O R V E S S"),Ivory,Plain);
    B.Box(V(3500,0,370),37,504,75,Iron);
    for(double z:{333.,409.})B.Box(V(3495,0,z),49,521,7,Brass);
    B.Box(V(3495,0,417),63,526,9,Frost);
    for(int s:{-1,1}){
        B.Rod(V(3494,s*241,0),V(3494,s*241,360),11,7,Iron,12);
        B.Box(V(3850+s*71,0,7),14,6490,13,Iron);
    }
    for(int j=-76;j<77;j++) B.Box(V(3850,j*42,0),243,23,6,Oak);
    B.Strand(V(3480,-248,345),V(3480,248,345),34,38,true);
    B.Stop(V(3625,0,178),V(52,3381,267));
    B.Stop(V(-716,0,234),V(34,3365,478));
    for(int s:{-1,1})B.Stop(V(1571,1622*s,261),V(2816,78,299));
    Display=B.Bake();
    B.Locomotive();
    Train=B.Bake(V(3850,0,6));
    B.Lamp(V(3551,-141,193),2827,610);
    Village=MakeShared<FVillage>();
    Village->Open(*this);
    if(!W->IsGameWorld())return;
    // Moving motes. Their centres sit at different depths in world space.
    for(int j=0;j<5800;j++){
        const double r=B.Range(.22,1.85);
        V Q(B.Range(-1099,4560),B.Range(-2008,2008),B.Range(-144,2022));
        B.Panel(Q+Z*r,Q-X*r*.67-Y*r*.61,Q-Z*r,Q+X*r*.67+Y*r*.61,Frost*B.Range(.04,.27),Bulb);
    }
    Snow=B.Bake(V::ZeroVector,false);
    // A lantern in the silhouette of the first passenger, drawn in filaments.
    for(int k=0;k<7;k++){
        B.Circle(Z*(k*12-39),X,Y,16+4*FMath::Cos(k*.84),1,Aqua*.39f,12);
    }
    for(int s:{-1,1}){
        B.Line(Y*s*13-Z*39,Y*s*18-Z*80,2,Aqua);
        B.Line(Y*s*17+Z*30,Y*s*29-Z*17,2,Aqua);
    }
    B.Circle(Z*58,Y,Z,15,1.8,Aqua);
    B.Circle(Z*58,X,Z,15,1.7,Aqua);
    B.Bead(Z*58,9,Ivory);
    Twin=B.Bake(V::ZeroVector,false);
    Twin->SetActorHiddenInGame(true);
    for(int s:{-1,1}){
        for(int j=0;j<27;j++){
            const double a=2*PI*j/27.;
            B.Bead((X*FMath::Cos(a)+Y*FMath::Sin(a))*73,5,Honey);
        }
        Seals.Add(B.Bake(V(3235,s*205,8),false));
        Seals.Last()->SetActorHiddenInGame(true);
    }
    Lookout=Stamp<ACameraActor>(W,V(-1389,-2410,2480),FRotator(-28,34,0));
    CastChecked<ACameraActor>(Lookout)->GetCameraComponent()->SetFieldOfView(74.f);
}
