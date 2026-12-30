#include "Bench.h"
#include "Components/TextRenderComponent.h"
#include "Math/RotationMatrix.h"

namespace DisplayArt {

void Maker::Letter(V P,V U,V Up,double H,const FString& Text,C Colour,Paint Which){
    auto* A=Stamp(World);
    auto* T=NewObject<UTextRenderComponent>(A);
    A->SetRootComponent(T);
    T->SetWorldLocationAndRotation(P, FRotationMatrix::MakeFromXZ(Up^U,Up).Rotator());
    T->SetWorldSize(float(H));
    T->SetText(FText::FromString(Text));
    T->SetHorizontalAlignment(EHTA_Center);
    T->SetVerticalAlignment(EVRTA_TextCenter);
    T->SetTextRenderColor(Colour.ToFColorSRGB());
    T->SetCastShadow(false);
    T->SetMobility(EComponentMobility::Movable);
    T->RegisterComponent(); Bind(A);
}

void Maker::Shopfront(V P,V A,double Width,int Style){
    const V U=Z^A;
    const int Key=Style%6;
    const double W=Width*.5,Depth=560;
    const bool Tall=Style%3==0;
    const double Eave=Tall?692:501,Peak=Eave+W*(.68+Key*.086);
    const C Coats[]={Pine,Ruby,C(.029f,.105f,.17f),C(.22f,.071f,.024f),C(.19f,.045f,.077f),C(.04f,.118f,.117f)};
    const C Colour=Coats[Key], Trim=Key%2?Ivory*.71f:Brass;
    auto Pt=[&](double a,double u,double z){return P+A*a+U*u+Z*z;};
    auto Plank=[&](double a,double u,double z,double l,double w,double h,C c){
        Block(Pt(a,u,z),A*(l*.5),U*(w*.5),Z*(h*.5),c);
    };
    // A half-timbered frame over the brick shell, with two setback glass bays.
    Block(Pt(Depth*.5,0,Eave*.5),A*(Depth*.5),U*W,Z*(Eave*.5),Frost,Timber,Key==3?1:0);
    Plank(Depth*.5,0,16,Depth+14,Width+8,32,Iron);
    Plank(-9,0,141,22,Width,242,Colour);
    for(int s:{-1,1}){
        const double Mid=s*(W*.5+32),Half=W*.5-43;
        Card(Pt(-31,Mid,130),U*Half,-Z*105,Frost,Shop,(Style+(s==1))%2);
        for(int k:{-1,1}){
            Plank(-29,Mid+k*Half,131,31,11,225,Colour*.64f);
            Plank(-46,Mid+k*Half,131,4,3,223,Brass);
        }
        for(double h:{21.,237.,259.})Plank(-27,Mid,h,42,Half*2+18,7,Trim);
        Plank(-27,Mid,26,42,Half*2+12,5,Frost);
        Plank(-41,Mid,64,15,Half*2,4,Brass);
        // Brass mullions catch the street lights even when the lamp behind goes out.
        for(double u:{-.88,.88})Plank(-34,Mid+Half*u,145,6,3,126,Brass);
        Plank(-30,s*(W-13),135,41,24,271,Colour);
        for(double h:{18.,32.,217.,224.,247.})Plank(-31,s*(W-13),h,44,27,7,Trim);
    }
    Plank(-15,0,118,18,121,231,Coal);
    Plank(-26,0,107,10,94,212,Colour*.77f);
    for(int i:{-1,1}){
        Plank(-31,53*i,110,18,8,220,Trim);
        Plank(-33,22*i,53,8,32,76,Colour);
    }
    Card(Pt(-36,0,152),U*39,-Z*49,Frost,Shop,3);
    Plank(-38,0,154,5,4,99,Trim);
    Plank(-38,0,151,5,84,4,Trim);
    Bead(Pt(-40,35,90),4,Brass,Plain);
    Plank(-38,0,4,45,132,8,Frost);
    Plank(-36,0,248,25,Width,39,Colour*.49f);
    const TCHAR* Names[]={TEXT("O S S E L I     &     C O"),TEXT("T H E   M A S K H O U S E"),TEXT("D H O R V E S S    P O S T"),
        TEXT("I N K    &    A T L A S"),TEXT("O V V A S H    |    C L O C K S"),TEXT("T H E   W I N T E R   P R E S S")};
    Letter(Pt(-50,0,248),U,Z,21,Names[Key],Ivory,Plain);
    for(double h:{228.,268.,280.}) Plank(-39,0,h,40,Width+11,6,Brass);
    Plank(-44,0,282,91,Width+17,9,Frost);
    Strand(Pt(-78,-W+12,277),Pt(-78,0,277),29,25,true);
    Strand(Pt(-78,0,277),Pt(-78,W-12,277),29,25,true);
    Lamp(Pt(-132,157,119),1100,409,Honey);

    for(int j=0;j<(Tall?2:1);j++){
        double H=383+j*191;
        Plank(-9,0,H+93,28,Width,16,Oak);
        for(int k=-1;k<=1;k++){
            const double u=k*W*.63;
            Plank(-13,u,H,21,115,161,Iron);
            Card(Pt(-25,u,H),U*49,-Z*72,Frost*(.33+.13*((Style+k+j+6)%4)),Shop,3);
            for(int s:{-1,1}){
                Plank(-15,u+57*s,H,28,8,165,Trim);
                Plank(-31,u+37*s,H,5,4,139,Colour);
                Plank(-18,u+72*s,H,18,19,149,Colour);
            }
            Plank(-30,u,H+8,5,101,5,Oak);
            Plank(-19,u,H-79,42,138,12,Oak);
            Plank(-20,u,H-71,45,139,7,Frost);
            Plank(-17,u,H+78,27,122,9,Trim);
        }
        for(double u:{-W+9.,-W*.34,W*.34,W-9.})Plank(-8,u,H,27,15,190,Oak);
    }
    for(int s:{-1,1}){
        const V Tip=Pt(0,0,Peak),End=Pt(0,s*W,Eave);
        Panel(End,Tip,Pt(0,0,Eave),Pt(0,0,Eave),Colour);
        V EndR=End+U*(24*s)-Z*20-A*46,TipR=Tip-A*46;
        const V ridge=TipR-EndR;
        V N=((-ridge)^A).GetSafeNormal();
        if(N.Z<0) N=-N;
        const V centre=(TipR+EndR)*.5+A*(Depth*.5+46);
        // Cope the fascia and fit irregular carved ice along the gable.
        Block(centre,A*(Depth*.5+46),ridge*.5,N*13,Oak);
        Block(centre+N*21,A*(Depth*.5+52),ridge*.507,N*12,Frost,Timber,3);
        Line(EndR-A*6,TipR-A*6,6,Trim);
        Line(Pt(-10,0,Eave),Pt(-10,s*W*.62,Eave+.39*(Peak-Eave)),6,Trim);
        Strand(EndR-A*12-Z*6,TipR-A*12-Z*6,7,26);
        for(int j=0;j<40;j++){
            V Q=EndR+ridge*(j/40.)-A*8;
            Rod(Q,Q-Z*Range(5,38),Range(1,4),.02,Frost,4);
        }
        for(int j=0;j<3;j++){
            double h=291+76*j;
            Card(Pt(Depth*.5,s*(W+2),h),A*61,-Z*31,Frost*.39f,Shop,3);
        }
        // Snow-covered side pilasters.
        for(int j=0;j<=4;j++) Plank(j*Depth/4.,W*s,Eave*.5,15,19,Eave,Oak);
    }
    Plank(-11,0,Eave,33,Width+22,22,Trim);
    Plank(-7,0,(Peak+Eave)*.5,26,12,Peak-Eave,Oak);
    const V Attic=Pt(-23,0,Eave+.347*(Peak-Eave));
    Card(Attic,U*41,-Z*42,Frost*.69f,Shop,3);
    Circle(Attic-A*4,U,Z,44,4,Brass);
    for(int i:{0,1})Plank(398,156,Peak-44+i*79,98+i*21,100+i*21,i?17:160,i?Frost:Ruby*.41f);
    Stop(Pt(Depth*.5-23,0,265),A.GetAbs()*(Depth*.5+19)+U.GetAbs()*W+Z*270);
}

void Maker::Sprig(V Start,V End,V Spread,double Sag,C Tint){
    // Three connected panels follow wood flexing under the weight of the snow.
    V PrevA=Start-Spread,PrevB=Start+Spread;
    for(int i=1;i<=3;i++){
        const double t=i/3.;
        const V Axis=Start+(End-Start)*t-Z*(4*Sag*t*(1-t));
        V D=Spread*(1.-.12*t);
        V A=Axis-D, B=Axis+D;
        Panel(PrevA,A,B,PrevB,Tint,Needles);
        LastUV(Needles,UV((i-1)/3.,.002),UV(t,.002),UV(t,.998),UV((i-1)/3.,.998));
        PrevA=A;PrevB=B;
    }
}

void Maker::Fir(V P,double H,bool Festive){
    const double R=H*Range(.228,.286);
    const bool Close=Festive || FMath::Abs(P.Y)<1000;
    Rod(P,P+Z*H,H*.026,.4,Oak,9);
    const int Tiers=Festive?23:Close?15:11;
    double Twist=Range(0,6);
    for(int j=0;j<Tiers;j++){
        const double t=double(j)/Tiers;
        const double h=H*(.147+.87*t);
        const double d=R*FMath::Pow(1.-t,.82)*Range(.87,1.075);
        const int Count=FMath::RoundToInt((Festive?17:Close?13:10)-4*t);
        Twist+=Range(1.11,2.1);
        for(int k=0;k<Count;k++){
            const double a=2*PI*(k+Range(0,.47))/Count+Twist;
            const V D=X*FMath::Cos(a)+Y*FMath::Sin(a), S=Z^D;
            const V Start=P+Z*(h+.039*H);
            const V Tip=P+D*(d*Range(.78,1.13))+Z*(h+Range(-.09,.018)*H*(1-t));
            const double Width=(Tip-Start).Size()*Range(.126,.201);
            const double Sag=Width*Range(.07,.49);
            const float Value=float(Range(.38,.95)+.09*t);
            const C Tone=C(.92f,.997f,1)*Value;
            if(Close)Rod(Start,Tip,Width*.073,.24,Oak,4);
            Sprig(Start,Tip,(S+Z*Range(-.41,.41))*Width,Sag,Tone);
            Sprig(Start,Tip,(S*Range(-.49,.49)-Z)*Width,Sag,Tone*.87f);
            if(Close){
                for(int sign:{-1,1}){
                    const double Cut=Range(.24,.58);
                    const V From=Start+(Tip-Start)*Cut-Z*Sag;
                    const V To=Tip-D*Width*.41+S*(sign*Width*Range(1.04,1.48))+Z*Width*Range(-.69,.3);
                    Sprig(From,To,(Z+S*(sign*.45))*Width*.64,Sag*.5,Tone);
                }
            }
            if(Festive){
                if((k+j)%5==1){
                    const V Q=Tip-D*4-Z*15;
                    Line(Tip,Q+Z*4,.51,Brass);
                    Globe(Q,Range(5.7,11),k%2?Ruby:Ivory,k%2?Plain:Alloy,2,10);
                }
                Bead(Tip+Z*3,Range(2.4,4.2),j%4?Honey:Ivory);
            }
        }
    }
    Sprig(P+Z*(H*.888),P+Z*(H*1.06),X*H*.034,0,Frost);
    Sprig(P+Z*(H*.888),P+Z*(H*1.06),Y*H*.034,0,Frost);
    if(Festive){
        V Top=P+Z*(H*1.111);
        for(int i=0;i<8;i++){
            double a=2*PI*i/8;
            V D=Y*FMath::Cos(a)+Z*FMath::Sin(a);
            Rod(Top,Top+D*(i%2?28:60),8,.2,Honey,5,Bulb);
        }
        Lamp(Top,2400,540);
        Lamp(P-X*R+Z*112,1700,511);
    }
}

void Maker::Globe(V P,double R,C Tint,Paint Which,int Tile,int Segments){
    const int Rows=FMath::Max(4,Segments/2);
    auto Pt=[&](int i,int j){
        double a=i*2.*PI/Segments,b=j*PI/Rows;
        const double r=R*FMath::Sin(b);
        return P+V(r*FMath::Cos(a),r*FMath::Sin(a),R*FMath::Cos(b));
    };
    for(int i=0;i<Segments;i++)for(int j=0;j<Rows;j++){
        int32 First=Sections[Which].Points.Num();
        Panel(Pt(i,j),Pt(i,j+1),Pt(i+1,j+1),Pt(i+1,j),Tint,Which,Tile);
        auto& Batch=Sections[Which];
        for(int k=0;k<4;k++){
            const V N=(Batch.Points[First+k]-P).GetSafeNormal();
            Batch.Normals[First+k]=N;
            Batch.Tangents[First+k]=FProcMeshTangent(FMath::Abs(N.Z)>.999?X:(Z^N).GetSafeNormal(),false);
        }
    }
}

void Maker::Crossing(){
    for(int k=0;k<29;k++){
        double x=1320+24*k;
        Box(V(x,0,-8),23.6,533,17,Frost*Range(.65,1),Timber,1);
        if(k%4==0)Box(V(x,0,-28),32,582,32,Oak);
        for(int s:{-1,1}){
            if(k%4==0){
                Box(V(x,260*s,41),22,22,139,Oak);
                Box(V(x,260*s,109),29,29,8,Brass);
                Box(V(x,260*s,117),31,31,9,Frost);
                if(k) Strand(V(x-96,253*s,93),V(x,253*s,93),26,12,true);
            }
        }
    }
    for(int s:{-1,1}){
        Box(V(1656,260*s,97),713,18,15,Oak);
        Box(V(1656,260*s,106),714,18,6,Frost);
        Box(V(1656,260*s,22),700,12,14,Oak);
        Stop(V(1656,267*s,40),V(355,19,106));
        Stop(V(1656,2280*s,130),V(352,2016,350));
        for(double x:{1320.,1992.})Standard(V(x,233*s,0));
    }
    for(double y=-3150;y<3301;y+=300){
        Box(V(1656,y,-94),720,302,48,Ice,Timber,3);
    }
}
}
