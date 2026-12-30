#include "Bench.h"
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
    auto* W=GetWorld();
    Maker B(W,this);
    B.Workshop();
    B.Bake(V::ZeroVector,false);
    auto Sun=[&](FRotator Turn,C Tint,float Power,bool Shadows){
        auto* L=W->SpawnActor<ADirectionalLight>();
        auto* D=CastChecked<UDirectionalLightComponent>(L->GetLightComponent());
        D->SetMobility(EComponentMobility::Movable);
        D->SetCastShadows(Shadows);
        D->SetLightColor(Tint,false);
        D->SetIntensity(Power);
        D->SetDynamicShadowDistanceMovableLight(5100);
        D->SetVolumetricScatteringIntensity(.28f);
        L->SetActorRotation(Turn);
    };
    Sun(FRotator(-46,201,0),C(.51f,.69f,1),2.9f,true);
    Sun(FRotator(-31,37,0),C(.49f,.6f,1),.81f,false);
    auto* Fog=W->SpawnActor<AExponentialHeightFog>();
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
    // Broad snow banks, brick road and a tabletop creek. The repeated cards are
    // offset to avoid a continuous mortar seam leading directly into the eye.
    for(int i=0;i<2;i++){
        double Left=i?2000:-2250,Right=i?4950:1312;
        const int Rows=11;
        double Stride=(Right-Left)/Rows;
        for(int j=0;j<Rows;j++){
            const double x=Left+(j+.5)*Stride;
            for(int k=-7;k<=7;k++){
                const double YCentre=k*449;
                B.Box(V(x,YCentre,-63),Stride+1,450,118,Frost*B.Range(.91,1.),Timber,3);
            }
            for(int k=-1;k<=1;k++){
                const double y=k*204;
                B.Card(V(x,y,-.4),Y*102.3,-X*(Stride*.501),Frost*B.Range(.76,.94),Timber,2);
            }
            if(i==0)for(int side:{-1,1}){
                B.Box(V(x,side*311,4),Stride,24,15,Iron);
                B.Box(V(x,side*311,13),Stride,23,5,Frost);
            }
        }
        for(int j=0;j<180;j++){
            double x=B.Range(Left,Right);
            double y=(j%2?1:-1)*B.Range(225,324);
            V Q(x,y,0);
            double Radius=B.Range(19,68);
            B.Rod(Q-Z*5,Q+Z*B.Range(1,7),Radius,Radius*.47,Frost,9);
            B.Rod(Q+Z,Q+Z*B.Range(3,8),Radius*.48,.3,Frost,9);
        }
    }
    B.Crossing();
    B.Bake();

    for(int s:{-1,1}){
        for(int j=0;j<5;j++){
            const double Pos=-1630+j*645;
            B.Shopfront(V(Pos,(j==4?459:417)*s,0),Y*s,629, j+(s<0?3:0));
            if(j>1)B.Standard(V(Pos-201,301*s,0));
            B.Fir(V(Pos+248,343*s,0),B.Range(219,359));
        }
        B.Bake();
        for(int j=0;j<2;j++) B.Shopfront(V(2350+644*j,944*s,0),Y*s,618,4+j+(s<0?1:3));
        if(s==1)for(int j=0;j<5;j++) B.Shopfront(V(4540,(j-2)*707,0),X,696,j+1);
        B.Bake();
        for(int j=0;j<18;j++){
            double x=B.Range(-2090,4250);
            B.Fir(V(x,B.Range(1710,3100)*s,0),B.Range(291,980));
        }
        B.Bake();
    }
    for(double x:{-490.,408.,1149.}){
        B.Strand(V(x,-419,592),V(x+128,419,586),173,36);
        B.Strand(V(x+244,-419,484),V(x-123,419,489),118,42);
    }
    B.Belfry(V(3070,-601,0));
    B.Fir(V(2610,507,0),894,true);
    B.Stop(V(2610,507,180),V(95,95,195));
    for(int j=0;j<4;j++){
        B.Fir(V(2070+j*110,765+j*27,0),B.Range(270,519));
        B.Fir(V(2240+j*135,-856+j*63,0),B.Range(313,578));
    }
    B.Bake();
    // Painted brass machine at the entrance. A second slip is already moving.
    B.Box(V(269,-151,52),70,64,103,Pine);
    B.Stop(V(269,-151,48),V(38,34,56));
    for(double h:{6.,18.,94.,106.})B.Box(V(269,-151,h),78,72,6,Brass);
    B.Box(V(276,-151,138),47,54,66,Ruby);
    B.Box(V(251,-151,150),7,51,6,Brass);
    B.Box(V(250,-151,128),6,44,11,Iron);
    B.Box(V(276,-151,172),57,67,7,Frost);
    B.Rod(V(276,-151,176),V(276,-151,190),17,8,Brass,16);
    B.Rod(V(276,-151,190),V(276,-151,207),8,6,Honey,12,Bulb);
    B.Lamp(V(183,-148,155),840,269);
    B.Letter(V(226,-151,63),Y,Z,10,TEXT("FARES"),Ivory,Plain);
    B.Bake();
    B.Box(V(224,-151,128),46,25,1.4,Honey*.66f,Bulb);
    B.Box(V(214,-151,129),1,27,1.5,Ruby);
    Portal=B.Bake();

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
    B.Letter(V(3480,0,371),Y,Z,32,TEXT("D H O R V E S S"),Ivory,Plain);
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
    Lookout=W->SpawnActor<ACameraActor>(V(-1389,-2410,2480),FRotator(-28,34,0));
    CastChecked<ACameraActor>(Lookout)->GetCameraComponent()->SetFieldOfView(74.f);
}
