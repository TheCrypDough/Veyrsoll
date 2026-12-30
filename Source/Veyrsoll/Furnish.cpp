#include "Maskhouse.h"
void FMaskhouse::Interior(DisplayArt::Maker& B){
    using namespace DisplayArt;
    B.Group=House;
    auto Bench=[&](V P,double Wide,double Deep,double Tall){
        B.Box(P+Z*Tall,Wide,Deep,8,Frost,Timber,1);
        B.Box(P+Z*(Tall-4),Wide+3,Deep+3,2,Brass);
        B.Box(P+Z*(Tall-16),Wide-9,Deep-9,23,Oak);
        for(int s:{-1,1}){
            for(int h:{-1,1}){
                V Vise=P+X*(s*(Wide*.5-9))+Y*(h*(Deep*.5-9));
                B.Rod(Vise,Vise+Z*(Tall-17),4,6,Oak,12);
                for(double z:{12.,19.,Tall*.64})B.Rod(Vise+Z*z,Vise+Z*(z+4),5.7,5.7,Brass,12);
            }
            B.Box(P+Y*(s*(Deep*.5-3))+Z*(Tall-15),Wide*.42,5,17,Frost,Timber,1);
            B.Globe(P+Y*(s*(Deep*.5+2))+Z*(Tall-15),2.62,Brass);
        }
        B.Stop(P+Z*Tall*.5,V(Wide*.5,Deep*.5,Tall*.5));
    };
    auto Spool=[&](V Q,double R,double H,C Tint){
        B.Rod(Q,Q+Z*H,R,R,Tint,16);
        for(int i=0;i<9;i++)B.Rod(Q+Z*(H*i/9.),Q+Z*(H*(i+.24)/9.),R+.14,R+.14,Tint*1.27f,14);
        for(double z:{0.,H}){
            B.Rod(Q+Z*z,Q+Z*(z+.9),R*1.2,R*1.2,Oak,14);
            B.Circle(Q+Z*(z+.92),X,Y,R*.88,R*.31,Ivory,14);
        }
    };
    auto Gooseneck=[&](V Base,V Side,double Scale){
        V Tip=Base+Z*57*Scale+Side*16*Scale;
        B.Rod(Base,Base+Z*3,14,11,Brass,24);
        B.Line(Base,Base+Z*41,1.88,Brass);
        B.Line(Base+Z*41,Tip,1.67,Brass);
        B.Rod(Tip-Z*16,Tip,17.,5.6,Frost,24,Alloy);
        B.Circle(Tip-Z*16,X,Y,17.,1.1,Brass);
        B.Globe(Tip-Z*14,7.,Honey,Bulb);
        B.Lamp(Tip-Z*26,1129,246,C(1,.62f,.3f));
    };
    V Counter(-153,192,0);
    Bench(Counter,202,74,94);
    B.Box(Counter+V(0,-34,40),181,8,71,Frost,Timber,1);
    B.Card(Counter+V(0,-39,42),-X*32,-Z*32,Ivory,Alloy,1);
    B.Card(Counter+V(8,0,98.2),-X*44,-Y*31,Frost,Cloth,2);
    Gooseneck(Counter+V(-74,0,98),X,.88);
    B.Box(Counter+V(38,-9,101),36,39,5,Frost,Cloth,0);
    for(int s:{-1,1}){
        B.Box(Counter+V(38+s*8,-10,104),15.57,33,1.8,Ivory);
        for(int j=0;j<13;j++)B.Box(Counter+V(38+s*8,j*2-21,105),B.Range(7,11),.19,.11,Oak);
    }
    B.Line(Counter+V(63,-8,99),Counter+V(64,-18,112),.71,Brass);
    B.Rod(Counter+V(64,-10,99),Counter+V(64,-10,105),3.,2.8,Iron);
    // The shelves are physical. Foreshortening reveals cases, waxes,
    // spools and completed faces, even with the doors shut.
    for(int floor=0;floor<2;floor++){
        V Wall(-251,337,276*floor);
        B.Box(Wall+Z*124-X*15,11,383,241,Frost,Timber,1);
        B.Stop(Wall+Z*124,V(17,193,123));
        for(int j=-2;j<=2;j++)B.Box(Wall+Y*j*96+Z*123,38,6,242,Oak);
        for(int j=0;j<5;j++){
            B.Box(Wall+Z*(j*53+21),43,392,7,Oak);
            B.Box(Wall+Z*(j*53+24)+X*21,2,393,2,Brass);
            if(j==4)continue;
            for(int k=0;k<4;k++){
                V Shelf=Wall+Y*(k*96-144)+Z*(j*53+25);
                const int Kind=(k+j*2+floor)%4;
                if(Kind==0||Kind==2){
                    for(int h:{-1,1})Porcelain(B,Shelf+Y*h*22+Z*23,Y,Z,38,(k+(h+1)/2+j)%4);
                }else if(Kind==1){
                    for(int h=-2;h<3;h++){
                        const double Height=B.Range(19.,40.);
                        const V Case=Shelf+Y*h*16;
                        B.Box(Case+Z*Height*.5,29,15.3,Height,Frost,Cloth,(k+j+h+4)%4);
                        B.Box(Case+X*15+Z*Height*.65,2,13,6,Brass);
                    }
                }else{
                    for(int h=0;h<6;h++)Spool(Shelf+V(B.Range(-4.,8.),h*14.-36.,0),B.Range(3.,5.),B.Range(9.,26.),h%3==0?Ruby:h%3==1?Ice:Ivory);
                }
            }
        }
        V Lamp(-15,394,249+floor*276);
        B.Line(Lamp,Lamp-Z*29,1.12,Brass);
        B.Circle(Lamp-Z*32,X,Y,34.,1.7,Brass,32);
        for(int k=0;k<9;k++){
            V D=V(FMath::Cos(k*2*PI/9.),FMath::Sin(k*2*PI/9.),0);
            V Head=Lamp+D*35-Z*31;
            B.Line(Lamp-Z*21,Head,1.,Brass);
            B.Rod(Head,Head+Z*13,2.21,2.21,Ivory);
            B.Globe(Head+Z*14,3.6,Honey,Bulb);
        }
        B.Lamp(Lamp-Z*42,2471,571,C(1,.67f,.37f));
        B.Lamp(V(84,48,176+276*floor),1388,388,C(.51f,.77f,1));
    }
    // A coat awaiting its owner. Flare follows the form underneath.
    V Stand(-164,529,0);
    B.Rod(Stand,Stand+Z*6,32,26,Oak,28);
    B.Line(Stand,Stand+Z*167,4.2,Brass);
    Cut(B,{{38,24,39,0,0,.087},{41,25,39.4,0,0,.09},{87,18.8,23,0,0,.045},
        {108,12,17},{131,13,23},{145,11,23},{148,12,18},{156,9,9}},Frost,2,13,41,Cloth,Stand);
    Cut(B,{{143,12,23},{147,15,24},{153,13,19},{159,9,8}},Ivory,1,16,38,Cloth,Stand);
    for(int s:{-1,1}){
        B.Rod(Stand+V(0,23*s,144),Stand+V(-5,32*s,82),9,6,Oak,12,Cloth);
        B.Line(Stand+V(0,33*s,141),Stand+V(-4,38*s,82),.94,Brass);
    }
    B.Globe(Stand+Z*168,5.3,Brass);
    B.Stop(Stand+Z*82,V(28,35,83));
    V Desk(-57,239,276);
    Bench(Desk,201,78,99);
    B.Card(Desk+Z*103.13,-X*61,-Y*37,Frost,Cloth,0);
    Gooseneck(Desk+V(78,-8,103),-X,.93);
    for(int j=0;j<5;j++)Spool(Desk+V(-82+j*11.,-2,103),4.55,14+j*1.8,j%2?Ruby:Ivory);
    B.Line(Desk+V(-79,5,116),Desk+V(-34,13,104),.21,Brass);
    for(int n=0;n<8;n++){
        V Pen=Desk+V(46.,6.+n*3.,104);
        B.Line(Pen-X*12,Pen+X*10,.73,Oak);
        B.Rod(Pen-X*12,Pen-X*17,.91,.15,Brass);
    }
    B.Rod(Desk+V(21,6,104),Desk+V(21,6,113),4.8,4.4,Brass,18);
    B.Rod(Desk+V(21,6,113),Desk+V(21,6,114),4.2,4.2,Ice,18);
    for(int s:{-1,1})B.Line(Desk+V(0,s*6,103),Desk+V(0,0,127),1.4,Oak);
    B.Lamp(Desk+V(0,88,73),694,236,C(1,.821f,.69f));
    B.Bake();
    Porcelain(B,V(0,0,0),X,Z,33,0);
    Faceplate=B.Bake(Desk+V(0,12,125));
    Faceplate->SetActorRelativeRotation(FRotator(0,0,-18));
    // A second shell is a little wire fitting on the counter.
    B.Circle(Z*11,Y,Z,9.4,.61,Brass);
    B.Line(V(0,0,0),V(0,0,15),1.26,Brass);
    B.Rod(-Z*1,Z,11.,9.,Oak,20);
    Sample=B.Bake(Counter+V(0,19,98.6));
    B.Group=nullptr;
}
