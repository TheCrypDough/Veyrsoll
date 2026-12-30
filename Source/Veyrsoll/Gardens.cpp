#include "Maskhouse.h"
namespace DisplayArt {
const C Ink(.026f,.06f,.132f), Turquoise(.17f,.63f,.72f), Paper(.996f,.97f,.8f);
void Townhouse(Maker& B,V P,double W,double Height,double Radius,int Style){
    auto Pos=[&](double x,double y,double z){return P+V(x,y,z);};
    C Pigment[]={Frost,C(1.07f,.79f,.52f),C(.57f,.98f,1.13f),C(1.08f,.66f,.72f)};
    C Tile[]={Frost,C(.72f,1.11f,.82f),C(.91f,.71f,1.14f),C(1.,.78f,.53f)};
    const double S=Style%2?1.:-1.;
    const double D=Radius*.77;
    B.Box(P+Y*Radius+Z*Height*.5,W*2,Radius*2,Height,Pigment[Style%4],Wash,1);
    for(int side:{-1,1}){
        B.Box(Pos(W*side,0,Height*.5),13,21,Height,Frost,Wash,3);
        B.Box(Pos(W*side,-11,Height*.5),3,4,Height,Ink);
        for(int k=0;k<2;k++){
            for(int j=0;j<3;j++){
                const V Frame=Pos((j-1)*W*.63,-13,Height*.68+k*14.);
                if(k==0){
                    B.Box(Frame,89,18,128,Frost,Wash,3);
                    B.Card(Frame-Y*10,-X*38,-Z*54,Paper*.5f,Shop,3);
                    B.Box(Frame-Y*11,5,6,110,Ink);
                    B.Box(Frame-Y*11,78,5,5,Ink);
                    B.Box(Frame-Z*61,104,37,11,Frost,Wash,3);
                }
                if(!j)B.Box(Pos(side*W*(.58+.21*k),-11,Height*.22),46,25,Height*.21,Frost,Wash,0);
            }
        }
        B.Panel(Pos(0,1,Height+D),Pos(W*side,1,Height),Pos(0,1,Height),Pos(0,1,Height),Pigment[Style%4],Wash,1);
        for(int j=0;j<5;j++){
            auto Roof=[&](double t,double y){
                return Pos(side*(W+44)*t,y-49.,Height+D*(1.-1.42*t+.49*t*t)+26.*FMath::Pow(t,8.));
            };
            double t=j/5.;
            const V A=Roof(t,0),D1=Roof(t+.201,0),U=Y*(2*Radius+92);
            B.Panel(A,A+U,D1+U,D1,Tile[Style%4],Wash,0);
            B.Line(A,D1,6.41,Turquoise);
            B.Line(A-Y*6,D1-Y*6,2.33,Ink);
            for(double k:{0.,1.})B.Line(A+U*k-Z*9,D1+U*k-Z*9,7.13,Ink);
        }
    }
    B.Card(Pos(0,-3,Height+63),-X*36,-Z*36,Paper*.62f,Shop,2);
    B.Circle(Pos(0,-6,Height+63),X,Z,45.,6.,Turquoise,36);
    B.Circle(Pos(0,-9,Height+63),X,Z,39.,2.7,Ink,36);
    B.Box(Pos(0,-10,110),117,29,220,Frost,Wash,3);
    B.Box(Pos(0,-30,110),3,3,213,Ink);
    B.Line(Pos(0,-61,Height+D),Pos(0,2*Radius+41,Height+D),7.,Ink);
    V Spire=Pos(S*W*.648,Radius,Height+D*.66);
    B.Rod(Spire-Z*173,Spire+Z*95,82,83,Paper,12,Wash);
    for(int j=0;j<7;j++){
        const double r=115.-16.*j;
        B.Rod(Spire+Z*(79.+j*29),Spire+Z*(115.+j*29),r,r-23.,Tile[Style%4],20,Wash);
        B.Circle(Spire+Z*(79.+j*29),X,Y,r,2.4,Ink,25);
    }
    B.Line(Spire+Z*260,Spire+Z*339,2.,Brass);
    B.Globe(Spire+Z*316,11.,Honey,Bulb,0,8);
    B.Strand(Pos(-W,-64,Height+7),Pos(W,-64,Height+7),66,19);
}
void Plum(Maker& B,V Ground,double Size){
    const V Top=Ground+V(B.Range(-41,41),B.Range(-37,37),Size*.71);
    B.Rod(Ground,Top,Size*.036,Size*.018,Oak,10);
    for(int j=0;j<12;j++){
        const V D=V(B.Range(-1,1),B.Range(-1,1),B.Range(-.13,.98));
        const V Q=Top+D*Size*.24;
        const V Branch=FMath::Lerp(Top-Z*(Size*.17),Q,.51)+V(21,-8,-31);
        B.Rod(Top-Z*(Size*.17),Branch,Size*.017,Size*.0098,Ink,7);
        B.Rod(Branch,Q,Size*.0098,.52,Ink,7);
        for(int k=0;k<13;k++){
            const V E=Q+V(B.Range(-1,1),B.Range(-1,1),B.Range(-1,1))*Size*.096;
            const C Tint=k%3==0?C(1.35f,.47f,.57f):Paper;
            B.Line(Branch,E,1.36,Ink);
            const double R=Size*B.Range(.025,.057);
            for(int petal=0;petal<5;petal++){
                const double angle=2.*PI*petal/5.;
                const V Fold=Z*FMath::Cos(angle)+X*FMath::Sin(angle);
                const V Tangent=Y^Fold;
                const V End=E+Fold*R+Y*B.Range(-8.,3.);
                B.Panel(E,End+Tangent*(R*.53),End-Tangent*(R*.53),E,Tint,Wash,1);
                B.Line(End-Tangent*R*.53,End+Tangent*R*.53,.43,Ink);
            }
            B.Bead(E-Y*2,2.8,Honey);
        }
    }
}
}
void FMaskhouse::Landscape(DisplayArt::Maker& B){
    using namespace DisplayArt;
    // The model maker turned a painted page up to make the opposite bank.
    // A bare strip of late winter still follows the railway.
    for(int i=1;i<=2;i++){
        const V P=Plot(i);
        B.Card(P+V(0,306,1.29),X*305,-Y*373,Paper,Wash,2);
        for(int j=0;j<4;j++){
            V D(j%2?289:-289,j>=2?629:-12,7);
            B.Line(P+D-X*FMath::Sign(D.X)*71,P+D,3.4,Brass);
            B.Line(P+D+Y*(j>=2?-63.:63.),P+D,3.4,Brass);
            B.Globe(P+D,6,Aqua*.63f,Bulb);
        }
        B.Card(P+V(0,-174,3.4),X*71,-Y*172,Paper,Wash,3);
        B.Lamp(P+V(84,-141,233),1589,492,C(.47f,.8f,1));
    }
    for(int j=0;j<5;j++){
        const double x=2191+j*311.;
        B.Card(V(x,1171,1.12),X*157,-Y*868,Paper,Wash,2);
    }
    for(int n=0;n<3;n++){
        for(int j=0;j<5;j++){
            const V P(2111+j*418.+n*109,1660+606*n,56+314*n);
            B.Box(P+V(0,302,-n*161-43),428,629,99+n*333,Paper,Wash,2);
            Townhouse(B,P,193.+B.Range(-12.,21.),B.Range(376,682),271.,j+n);
        }
        B.Bake();
    }
    for(int j=0;j<5;j++){
        V P(2191+303*j,1512,0);
        Plum(B,P,B.Range(282.,473.));
    }
    Plum(B,V(3294,695,0),561.);
    for(int j=0;j<180;j++){
        const V P(B.Range(2083.,3461.),B.Range(334.,614.),4.);
        if(FMath::Abs(P.X-2350)<127||FMath::Abs(P.X-2962)<129)continue;
        const V Head=P+V(B.Range(-7.,7.),B.Range(-3.,3.),B.Range(6.,26.));
        B.Line(P,Head,.32,Pine);
        for(int i=0;i<4;i++)B.Bead(Head+V(2.8*FMath::Cos(i*1.57),2.8*FMath::Sin(i*1.57),0),3.21,i%2?Paper:Ivory,Wash);
        B.Bead(Head+Z,1.81,Honey);
    }
    B.Box(V(305,711,1.17),588,625,.54,Frost*.7f,Timber,2);
    for(int s:{-1,1}){
        B.Line(V(305+288*s,406,4),V(305+288*s,1035,4),2.7,Brass);
        B.Bead(V(305+288*s,406,5),6.5,Honey);
    }
    B.Bake();
}
