#include "Bench.h"

namespace DisplayArt {

// Variable-height running bond. A shared frost bed shows through the joints.
// Collision stays smooth underfoot and the stone bevels catch passing lamplight.
void Maker::Paving(double Left,double Right){
    const double MinX=FMath::Max(Left,-787.);
    const double MaxX=FMath::Min(Right,3606.);
    const int Columns=FMath::RoundToInt((MaxX-MinX)/17.3);
    const double Pitch=(MaxX-MinX)/Columns;
    for(int c=0;c<Columns;c++){
        double Start=-309+(c%2)*13;
        const double x=MinX+(c+.5)*Pitch;
        while(Start<300){
            const double Width=Range(22.,34.);
            const double Run=FMath::Min(Width,306.-Start);
            if(Run<5)break;
            const double y=Start+Run*.5;
            Start+=Run;
            const double Water=.5+.5*FMath::Sin(.018*x+.34*FMath::Sin(.062*y));
            const float Tone=float(Range(.41,.74)-.14*Water);
            const C Slate=C(.765f,.78f,.9f)*Tone;
            const double h=Range(.14,1.1);
            const double Angle=Range(-.04,.04);
            V A=V(FMath::Cos(Angle),FMath::Sin(Angle),Range(-.019,.019))*(Pitch*.5-.39);
            V B=V(-FMath::Sin(Angle),FMath::Cos(Angle),Range(-.021,.021))*(Run*.5-.41);
            V P(x,y,h);
            const double u=Range(.013,.34),v=Range(.013,.34);
            const double w=Range(.062,.116);
            auto Coord=[&](const V& Point){return UV(u+(Point.Y-y+Run*.5)*w/Run,v+(x-Point.X+Pitch*.5)*w/Run);};
            const double a=Range(.81,.91), b=Range(.86,.94);
            V Corners[]={P-A+B,P-A-B,P+A-B,P+A+B};
            V Table[]={P-A*a+B*b,P-A*a-B*b,P+A*a-B*b,P+A*a+B*b};
            auto Face=[&](V p0,V p1,V p2,V p3,C Colour){
                Panel(p0,p1,p2,p3,Colour,Setts);
                LastUV(Setts,Coord(p0),Coord(p1),Coord(p2),Coord(p3));
            };
            Face(Table[0],Table[1],Table[2],Table[3],Slate);
            for(int i=0;i<4;i++){
                const int j=(i+1)%4;
                Face(Table[j],Table[i],Corners[i]-Z*1.67,Corners[j]-Z*1.67,Slate*.69f);
            }
        }
        if(c%29==28)Bake();
    }
    for(int s:{-1,1}){
        Snowbank(V((MinX+MaxX)*.5,310*s,-2),X,(MaxX-MinX)*.5,56,18);
        Snowbank(V((MinX+MaxX)*.5,334*s,-2),X,(MaxX-MinX)*.5,77,28);
    }
}

void Maker::Snowbank(V P,V Along,double Half,double Depth,double Height){
    const V Across=Z^Along;
    const double Seed=Range(-12,27);
    const int Rows=10,Count=FMath::Clamp(FMath::RoundToInt(Half/6.),3,235);
    auto Pos=[&](double t,double y){
        const double a=Seed+t*Half*.078;
        const double n=FMath::PerlinNoise2D(FVector2D(a*.49,Seed+y*1.33));
        const double e=FMath::PerlinNoise2D(FVector2D(a*1.44,y*3.21));
        const double Radius=Depth*(1.+n*.47+.16*e);
        const double D=FMath::Max(0.,1.-y*y)*FMath::Clamp(5.*(1.-t*t),0.,1.);
        const double h=Height*FMath::Pow(D,1.63)*(.82+n*.54+.24*e);
        return P+Along*(Half*t)+Across*y*Radius+Z*(h-.36);
    };
    for(int i=0;i<Count;i++)for(int j=0;j<Rows;j++){
        const int k=Sections[Powder].Points.Num();
        auto At=[&](int a,int b){return Pos((i+a)*2./Count-1,(j+b)*2./Rows-1);};
        Panel(At(0,0),At(1,0),At(1,1),At(0,1),Frost, Powder,1);
        for(int r=0;r<4;r++){
            const double a=(i+(r==1||r==2))*2./Count-1;
            const double b=(j+(r>1))*2./Rows-1;
            const V U=(Pos(a+.0008,b)-Pos(a-.0008,b)).GetSafeNormal();
            const V N=(U^(Pos(a,b+.02)-Pos(a,b-.02))).GetSafeNormal();
            Sections[Powder].Normals[k+r]=N;
            Sections[Powder].Tangents[k+r]=FProcMeshTangent(U,false);
            Sections[Powder].Tex[k+r]=UV(.52+.451*FMath::Abs(FMath::Sin(a*Half*.009)),.25+.21*b);
        }
    }
}

void Maker::FarePress(){
    const V Centre(269,-151,0);
    auto Pt=[&](double x,double y,double z){return Centre+V(x,y,z);};
    Stop(Pt(0,0,88),V(38,39,90));
    Box(Pt(0,0,48),70,73,96,Frost,Setts,2);
    Box(Pt(0,0,7),82,84,14,Iron);
    for(double h:{14.,19.,91.,97.})Box(Pt(0,0,h),79,82,4,Brass);
    for(int s:{-1,1}){
        Rod(Pt(-34,s*35,19),Pt(-34,s*35,92),4.1,4,Brass,16);
        Card(Pt(.1,s*36.7,54),-s*X*31,-Z*31, Ivory,Alloy,1);
    }
    Card(Pt(-35.4,0,54),Y*30,-Z*32, Frost,Alloy,1);
    Box(Pt(2,0,135),64,75,72,Ruby);
    Box(Pt(2,0,135),63,74,71,Frost,Alloy,3);
    Card(Pt(-30.7,0,135),Y*37.4,-Z*36.1, Frost,Alloy,0);
    for(int s:{-1,1}){
        Card(Pt(2,s*37.8,135),-s*X*31,-Z*35,Frost,Alloy,3);
        for(int k:{-1,1}){
            V Base=Pt(2+32*k,s*37,99);
            Rod(Base,Base+Z*72,2,2,Brass,12);
            for(double h:{2.,6.,66.,70.})Rod(Base+Z*h,Base+Z*(h+1.5),2.8,2.8,Brass);
            Globe(Base+Z*76,3.7,Ivory,Alloy,2,8);
        }
    }
    for(double h:{99.,171.,175.})Box(Pt(2,0,h),71,81,3,Brass);
    Box(Pt(-35,0,106),16,43,2.2,Brass);
    // Actual hinge and rim follow the dial in the engraved faceplate.
    V Dial=Pt(-31.8,0,147.4);
    Circle(Dial,Y,Z,17.6,1.05,Brass,36);
    Globe(Dial-X*1.4,1.7,Ivory,Alloy,2,10);
    for(int k=0;k<12;k++){
        const double a=PI*k/6;
        Bead(Dial+(Y*FMath::Sin(a)+Z*FMath::Cos(a))*18.85, .45,k==9?Aqua:Honey*.38f);
    }
    V Handle=Pt(0,38,136);
    Rod(Handle,Handle+Y*12,7,6,Brass,14);
    Line(Handle+Y*10,Handle+Y*10+Z*24-X*9,2,Brass);
    Globe(Handle+Y*10+Z*24-X*9,5.6,Ruby,Plain);
    Snowbank(Pt(-14,0,177),Y,42,15,3.8);
    Rod(Pt(2,0,176),Pt(2,0,184),21,12,Brass,28);
    Circle(Pt(2,0,184),X,Y,13,1.5,Iron);
    Globe(Pt(2,0,192),9,Honey*.44f,Bulb,0,14);
    for(int k=0;k<5;k++){
        V Rad=X*FMath::Cos(k*.4*PI)+Y*FMath::Sin(k*.4*PI);
        Line(Pt(2,0,184)+Rad*11,Pt(2,0,201)+Rad*7,.88,Iron);
    }
    Rod(Pt(2,0,201),Pt(2,0,207),11,3,Brass,18);
    Globe(Pt(2,0,208),2.9,Ivory,Alloy,2,10);
    Lamp(Pt(-84,22,153),528,237);
    Lamp(Pt(1,0,195),190,128);
    Bake();
    // Two individually perforated paper slips emerge from the clock.
    for(int slip:{-1,1}){
        V A=Pt(-31,slip*8.1,109),B=Pt(slip<0?-67:-59,slip*8.5,111);
        V D=Y*7.25;
        Panel(A-D,A+D,B+D,B-D, Ivory);
        Panel(B-D,B+D,B+D-X*5-Z*6,B-D-X*5-Z*6,Ivory);
        for(double y:{-6.,6.})Line(A+Y*y+Z*.22,B+Y*y+Z*.22,.18,Ruby);
        for(int i=0;i<5;i++){
            double x=.1+i*.13;
            V Q=FMath::Lerp(A,B,x)+Z*.31;
            Line(Q-Y*4,Q+Y*(i%2?2:4),.17,Iron);
        }
        for(int i=-2;i<=2;i++)Bead(B+X*4+Y*(i*2.45)+Z*.25,.38,Iron,Plain);
    }
}
}
