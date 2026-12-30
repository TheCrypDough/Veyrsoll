#include "Maskhouse.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"

FVector FMaskhouse::Plot(int Where){
    static const FVector Pads[]={{305,410,0},{2350,694,0},{2962,694,0},{2550,-1418,0}};
    return Pads[FMath::Clamp(Where,0,3)];
}
const TCHAR* FMaskhouse::Address(int Where){
    static const TCHAR* Names[]={TEXT("Irvaskel"),TEXT("the lower garden"),TEXT("the upper garden"),TEXT("the steward's yard")};
    return Names[FMath::Clamp(Where,0,3)];
}
bool FMaskhouse::Occupied(FVector P,int ParcelId,int Reach)const{
    auto D=P-Plot(ParcelId);
    return FMath::Abs(D.X)<287+Reach&&D.Y>-10-Reach&&D.Y<628+Reach&&D.Z<827+Reach&&D.Z>-12;
}
namespace DisplayArt {
void Layers(AActor* A,bool Visible){
    if(A&&A->GetRootComponent())A->GetRootComponent()->SetVisibility(Visible,true);
}
void Porcelain(Maker& B,V At,V Right,V Up,double Height,int Style){
    const auto Out=Up^Right;
    // Porcelain bulges forward around the brow, nose, lips and cheekbones.
    // In the restored mask the finer crack catches a thin gilt wire.
    const double Width=.76*Height;
    constexpr int Rows=32,Steps=28;
    auto Point=[&](double a,double j){
        const double t=.018+j*.958;
        const double x=FMath::Sqrt(FMath::Max(0.,1.-FMath::Square(2*t-1.)))*(.96-.32*t+.23*FMath::Sin(t*4.42))*a;
        auto G=[](double q,double centre,double r){return FMath::Exp(-FMath::Square((q-centre)/r));};
        const double R=.162*(1.-x*x)*FMath::Sin(PI*t)+.041*G(t,.32,.067)*G(FMath::Abs(x),.39,.41)
            +G(x,0,.147)*(.093*G(t,.58,.072)+.062*G(t,.499,.153))-.019*G(t,.43,.06)*G(FMath::Abs(x),.46,.25)
            +.045*G(t,.745,.052)*G(x,0,.31)+.049*G(t,.862,.16);
        const V P=At+Out*(Height*R)+Right*(Width*.455*x)+Up*(Height*(.5-t));
        const UV T(.5*(Style%2)+.249+.167*x,.5*(Style/2)+.48*t+.002);
        return TPair<V,UV>(P,T);
    };
    for(int j=0;j<Rows;j++)for(int i=0;i<Steps;i++){
        double a=2.*i/Steps-1.,b=a+2./Steps;
        auto TL=Point(a,j*1./Rows),TR=Point(b,j*1./Rows),BL=Point(a,(j+1.)/Rows),BR=Point(b,(j+1.)/Rows);
        B.Panel(TL.Key,TR.Key,BR.Key,BL.Key,Frost,Mask);
        B.LastUV(Mask,TL.Value,TR.Value,BR.Value,BL.Value);
        if(i==0||i==Steps-1){
            V L=i==0?TL.Key:TR.Key,R=i==0?BL.Key:BR.Key;
            B.Line(L,R,Height*.0081,Brass);
        }
    }
}
}

void FMaskhouse::Layout(DisplayArt::Maker& B){
    using namespace DisplayArt;
    // Both coats share these exact walkable floors, doors and cover. The
    // staircase rises 276 cm without a teleport, including at low framerates.
    B.Group=House;
    B.Box(V(0,310,-4),588,644,11,Oak);
    for(int i=-9;i<=9;i++){
        B.Box(V(i*30,310,1.3),29.81,628,2.47,Frost*.73f,Timber,1);
    }
    B.Card(V(-43,316,2.8),X*64,-Y*286,Frost,Cloth,2);
    for(int s:{-1,1}){
        B.Box(V(280*s,310,286),15,620,572,Frost,Timber,0);
        B.Stop(V(280*s,310,286),V(8,311,286));
        B.Box(V(269*s,310,38),8,620,76,Oak);
        for(double h:{4.,77.,256.,284.,534.}){
            B.Box(V(268*s,310,h),15,620,11,Oak);
            B.Box(V(259*s,310,h+6),3,620,2,Brass);
        }
    }
    for(int i=0;i<2;i++){
        const double y=i?620.:0.;
        const double offset=i?-22.:0.;
        for(int s:{-1,1}){
            const double Edge=offset+s*76.,Length=280.-FMath::Abs(Edge);
            B.Stop(V(Edge+s*Length*.5,y,298),V(Length*.5,8,298));
            B.Box(V(Edge+s*Length*.5,y,38),Length,14,76,Oak);
            B.Box(V(Edge+s*Length*.5,y,255),Length,14,83,Oak);
            B.Box(V(Edge+s*Length*.5,y,328),Length,14,67,Frost*.82f,Timber,0);
            B.Box(V(Edge+s*Length*.5,y,539),Length,14,58,Oak);
            for(double z:{78.,212.,354.,508.}){
                B.Box(V(Edge+s*Length*.5,y,z),Length+6,29,8,Oak);
                B.Box(V(Edge+s*Length*.5,y,z+5),Length+9,31,2,Brass);
            }
            for(int n=0;n<6;n++){
                const double x=Edge+s*Length*n/5.;
                B.Box(V(x,y,286),n==0||n==5?13:4,13,563,Oak);
                B.Box(V(x,y,286),n==0||n==5?4:1.1,16,563,Brass);
            }
            for(double h:{119.,174.,411.,459.})B.Box(V(Edge+s*Length*.5,y,h),Length,7,4,Brass);
            B.Box(V(offset+s*76,y,143),12,28,286,Oak);
        }
        B.Box(V(offset,y,262),152,19,75,Oak);
        B.Box(V(offset,y,322),152,19,67,Frost,Timber,0);
        B.Box(V(offset,y,538),152,19,58,Oak);
        for(int n=-2;n<=2;n++)B.Box(V(offset+28*n,y,429),5,11,160,Oak);
        for(double h:{351.,392.,457.,510.})B.Box(V(offset,y,h),158,12,6,Brass);
        B.Stop(V(offset,y,399),V(76,9,176));
    }
    // Upper gallery and opening. A handrail keeps the edge and stair visible
    // in both looks. A shallow gap in each door lets out a ribbon of light.
    B.Box(V(-73,309,267),405,616,18,Frost,Timber,1);
    B.Stop(V(-73,309,266),V(202.5,308,10));
    B.Box(V(201,559,267),149,118,18,Frost,Timber,1);
    B.Stop(V(201,559,266),V(74.5,59,10));
    for(int i=0;i<16;i++){
        const double h=(i+1)*17.25;
        const double y=108.+(i+.5)*24.5;
        B.Box(V(201,y,h-10),141,24.8,20,Oak);
        B.Box(V(201,y-12.54,h-.79),141,3.6,2.2,Brass);
        B.Box(V(201,y,h+.07),92,24.8,.3,Frost,Cloth,0);
        B.Stop(V(201,y,h*.5-1),V(70.5,12.25,h*.5+1));
        if(i%2==0){
            B.Rod(V(139,y,h-9),V(139,y,h+82),4.5,2.8,Oak);
            B.Globe(V(139,y,h+84),5,Brass);
        }
    }
    B.Line(V(139,109,90),V(139,506,369.5),4.2,Oak);
    B.Line(V(139,109,95),V(139,506,374.5),1.09,Brass);
    B.Stop(V(131,316,188),V(4,172,188));
    B.Stop(V(131,72,322),V(4,72,48));
    for(int n=0;n<16;n++){
        const double y=20.+n*30.9;
        B.Rod(V(126,y,272),V(126,y,361),n%5?2.:4.,n%5?1.66:3.3,Oak);
        if(n%5==0)B.Globe(V(126,y,369),6.7,Ivory,Alloy,2,12);
    }
    B.Box(V(126,252,362),9,481,9,Oak);
    B.Box(V(126,252,366),11,449,2,Brass);
    B.Box(V(0,310,560),579,630,15,Oak);
    for(double y:{119.,332.,542.})B.Box(V(0,y,546),559,21,19,Oak);
    B.Bake();
    for(int i=0;i<2;i++){
        const V Hinge(i?-98:-76,i?620:0,0);
        // A solid frame and small diamond light at eye height.
        for(int n=0;n<10;n++)B.Box(V(7.5+15*n,0,111),14.96,7,222,Frost,Timber,1);
        for(double h:{12.,74.,209.})B.Box(V(75,0,h),149,11,9,Oak);
        for(double x:{7.,143.})B.Box(V(x,0,111),12,10,222,Oak);
        for(int s:{-1,1}){
            V Face=V(75,s*5.7,143);
            B.Circle(Face,X,Z,33,3.,Brass,40);
            B.Circle(Face,X,Z,36,1.2,Brass,40);
            B.Circle(Face,X,Z,31,1.,Honey,40);
            Porcelain(B,Face,X*s,Z,49,3);
            B.Line(V(132,0,103),V(132,s*14,103),2.31,Brass);
            B.Globe(V(132,s*14,103),5.8,Brass);
        }
        Doors[i]=B.Bake(Hinge);
    }
}
