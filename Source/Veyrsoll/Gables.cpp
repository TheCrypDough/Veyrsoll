#include "Maskhouse.h"

namespace DisplayArt {
// A curved eave with individual bays, a peaked metal lip and two downpipes.
void Ridge(Maker& B,V Base,double W,double Depth,double Rise,bool Local){
    const C Ink=Local?C(.042f,.128f,.26f):Iron;
    for(int s:{-1,1}){
        auto Point=[&](double f,double d){
            const double Edge=Local?FMath::Pow(f,3.)*24.:0.;
            double z=Rise*(1.-1.23*f+.23*f*f)+Edge;
            return Base+V(s*W*f,d,z);
        };
        for(int j=0;j<5;j++){
            double u=j*.2,v=u+.202;
            for(int k=0;k<3;k++){
                double y=k*Depth/3.,dy=Depth/3.;
                B.Panel(Point(u,y),Point(u,y+dy+.4),Point(v,y+dy+.4),Point(v,y),Frost,Local?Wash:Powder,Local?0:1);
            }
            for(double y:{0.,Depth}){
                const V A=Point(u,y),D=Point(v,y);
                B.Line(A-Z*11,D-Z*11,13,Ink);
                B.Line(A-Z*9-Y*7,D-Z*9-Y*7,7.2,Local?Ice:Brass);
                B.Line(A,D,6.2,Local?C(.08f,.24f,.38f):Frost);
                for(int q=0;q<6;q++){
                    V P=FMath::Lerp(A,D,q/6.)-Y*15-Z*14;
                    B.Bead(P,4.,Local?Aqua*.44f:Honey);
                    if(!Local&&B.Range(0,1)<.51)B.Rod(P+Y*6,P+Y*6-Z*B.Range(10,39),3.6,.24,Ice,5);
                }
            }
        }
        B.Line(Point(1,0)-Z*11,Point(1,Depth)-Z*11,13,Ink);
        for(int j=0;j<4;j++){
            const V At=Point(1.,Depth*(.13+.25*j));
            B.Line(At,At-X*(s*55)-Z*75,6,Ink);
        }
    }
    B.Line(Base+Z*Rise,Base+Y*Depth+Z*Rise,10,Local?Ice:Brass);
}
void Dormer(Maker& B,V Base,V A,double R,bool Local){
    const C Ink=Local?C(.052f,.21f,.244f):Oak;
    V U=Z^A;
    const V Front=Base-A*2;
    B.Card(Front,U*(R+.5),-Z*(R*1.17),Frost,Shop,3);
    for(int i:{-1,1}){
        const V P=Front+U*(i*R);
        B.Line(P-Z*R*1.24,P+Z*R*1.16,R*.115,Ink);
        B.Line(P+Z*R*1.16,Front+Z*R*1.64,R*.121,Ink);
        B.Line(P-Z*R*1.24,Front-Z*R*1.24,R*.121,Ink);
    }
    B.Line(Front-Z*R*1.13-A*3,Front+Z*R*1.11-A*3,2.4,Ink);
    B.Line(Front-U*R-A*3,Front+U*R-A*3,2.4,Ink);
}
}
void FMaskhouse::Decorate(DisplayArt::Maker& B,bool Local){
    using namespace DisplayArt;
    B.Group=House;
    auto* Frame=B.Bake();
    B.Group=Frame;
    Coats[Local?1:0]=Frame;
    const Paint Brick=Local?Wash:Timber;
    const C Bright=Local?C(.71f,1.13f,1.3f):Frost;
    const C Rail=Local?C(.03f,.119f,.215f):C(.16f,.014f,.026f);
    const C Lip=Local?C(.096f,.247f,.42f):Brass;
    for(int s:{-1,1}){
        for(int j=0;j<2;j++){
            const V P=V(291*s,155+j*310,295);
            B.Box(P,7,311,570,Bright,Brick,Local?1:0);
            B.Box(P+Z*8,8,310,26,Rail);
            for(double z:{140.,411.}){
                Dormer(B,V(299*s,P.Y-58,z),-X*s,46,Local);
                Dormer(B,V(299*s,P.Y+58,z),-X*s,46,Local);
            }
        }
        B.Rod(V(s*296,11,4),V(s*296,11,570),8,8,Lip);
        for(int i=0;i<2;i++){
            const double y=i?626.:-6.;
            const double out=i?1.:-1.;
            for(double x:{80.,278.}){
                B.Box(V(x*s,y,284),23,36,570,Bright,Brick,Local?3:1);
                B.Box(V(x*s,y+13*out,291),11,17,554,Rail);
                for(double z:{21.,69.,222.,252.,312.,349.,519.,553.}){
                    B.Box(V(x*s,y,z),34,47,6,Lip);
                    B.Box(V(x*s,y,z+7),28,43,8,Rail);
                }
                B.Box(V(x*s,y+out*23,149),2.4,3,134,Lip);
            }
            B.Box(V(s*177,y,36),177,15,73,Bright,Brick,Local?1:0);
            B.Box(V(s*177,y,32),158,23,43,Rail);
            B.Box(V(s*177,y,32),141,26,29,Bright,Brick,Local?3:1);
            for(double h:{79.,217.,353.,508.}){
                B.Box(V(s*177,y,h),193,41,11,Rail);
                B.Box(V(s*177,y,h+7),194,45,3,Lip);
                if(!Local)B.Box(V(s*177,y,h+11),190,47,6,Frost);
            }
        }
        // Tall window display. A passerby can look through to the order.
        B.Box(V(s*176,18,86),164,29,13,Oak);
        for(int j=0;j<3;j++){
            double x=s*176+(j-1)*56;
            const int Type=(j+2+(s>0))%4;
            V Q(x,16,143+(j%2)*17);
            B.Line(V(x,16,89),Q,2.92,Brass);
            B.Globe(Q-Z*22,6.1,Ivory,Alloy,2);
            Porcelain(B,Q,-X,Z,49.,Type);
            B.Globe(V(x,-23,99),2.33,Honey,Bulb);
        }
    }
    for(double y:{-12.,632.}){
        B.Box(V(0,y,247),589,33,47,Rail);
        for(double h:{222.,270.,290.,344.,534.,561.})B.Box(V(0,y,h),612,39,8,Lip);
        B.Box(V(0,y,317),561,23,43,Bright,Brick,Local?1:0);
        for(int i=-7;i<=7;i++){
            B.Block(V(i*37,y,317),V(12,0,12),Y*15,V(-12,0,12),Rail);
            B.Block(V(i*37,y,317),V(4,0,4),Y*17,V(-4,0,4),Lip);
        }
        B.Box(V(0,y,546),591,31,20,Rail);
        for(int s:{-1,1}){
            B.Panel(V(0,y,831),V(s*289,y,543),V(0,y,543),V(0,y,543),Bright,Brick,Local?1:0);
            B.Line(V(s*258,y-7,553),V(0,y-7,785),9,Rail);
            B.Box(V(s*119,y,633),16,24,168,Rail);
        }
    }
    B.Box(V(0,-32,246),476,7,40,Rail);
    B.Letter(V(0,-37,246),-X,Z,31,TEXT("Q A S S U R E K"),Ivory,Plain);
    B.Box(V(0,-9,426),11,19,158,Rail);
    B.Line(V(-279,-16,380),V(279,-16,380),2.1,Lip);
    B.Line(V(-279,-16,492),V(279,-16,492),2.1,Lip);
    for(double y:{-24.,644.}){
        V Centre(0,y,648);
        B.Circle(Centre,X,Z,80.,9.,Rail,43);
        B.Circle(Centre-Y*4,X,Z,75.,4.,Lip,44);
        for(int k=0;k<41;k++){
            double a=k*2*PI/41.;
            V D=Z*FMath::Cos(a)+X*FMath::Sin(a);
            B.Line(Centre,Centre+D*73.,5.98,Rail);
            B.Bead(Centre+D*83-Y*9,3.5,Local?Aqua:Honey);
        }
        Porcelain(B,Centre-Y*9,-X,Z,129,Local?3:0);
    }
    Ridge(B,V(0,-62,547),331,736,288,Local);
    for(int s:{-1,1}){
        const V P(s*184,296,642);
        B.Box(P,85,335,121,Bright,Brick,Local?1:0);
        for(int j=-1;j<=1;j++){
            Dormer(B,P+V(s*46,j*99,0),-X*s,39.,Local);
        }
        B.Block(P+Z*64,X*76,Y*184,Z*8, Bright,Local?Wash:Powder,Local?0:1);
    }
    V Flue(182,498,769);
    B.Box(Flue,83,91,298,Bright,Brick,Local?3:0);
    B.Box(Flue+Z*143,103,110,17,Rail);
    B.Box(Flue+Z*154,109,115,9,Local?Ice:Frost);
    for(int i:{-1,1})B.Rod(Flue+X*i*22+Z*141,Flue+X*i*22+Z*186,19,17,Lip,18);
    if(!Local){
        B.Strand(V(-279,-38,294),V(0,-38,294),19.,36,true);
        B.Strand(V(0,-38,294),V(279,-38,294),19.,36,true);
        for(int s:{-1,1}){
            B.Strand(V(79*s,-32,508),V(278*s,-32,508),54.,27,true);
            for(int j=0;j<3;j++)B.Sprig(V(86*s,-27,291+j*7),V(s*(177+j*41),-54,263+j*10),Z*15,9.,Frost);
        }
    }else{
        for(int i=0;i<14;i++){
            V P((i-6.5)*38,-42,292);
            B.Line(P,P-Z*B.Range(4.,17.),.9,Lip);
            B.Globe(P-Z*15,6.6,Ice,Wash,0,8);
        }
    }
    B.Bake();
    B.Group=House;
}
