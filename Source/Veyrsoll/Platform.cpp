#include "Bench.h"

namespace DisplayArt {
void Maker::Belfry(V P){
    Box(P+Z*575,445,440,1150,Frost,Timber,0);
    for(int s:{-1,1})for(int k:{-1,1}){
        Box(P+X*(226*s)+Y*(221*k)+Z*599,24,24,1198,Iron);
        Rod(P+X*(226*s)+Y*(221*k)+Z*1184,P+X*(226*s)+Y*(221*k)+Z*1412,47,1,Iron);
        Bead(P+X*(226*s)+Y*(221*k)+Z*1410,7,Honey);
    }
    for(double h:{42.,368.,436.,742.,782.,1153.,1184.}){
        Box(P+Z*h,501,498,23,Oak);
        Box(P+Z*(h+13),512,513,9,Frost);
        Box(P+Z*(h-13),487,488,6,Brass);
    }
    for(int k=0;k<4;k++){
        V Out=k==0?-X:k==1?Y:k==2?X:-Y;
        V Side=Out^Z;
        V Face=P+Out*243+Z*974;
        Card(Face, Side*148,-Z*148, Ivory,Shop,2);
        Circle(Face+Out*6,Side,Z,145,6,Brass,48);
        for(int i:{-1,0,1}){
            V Window=P+Out*228+Z*574+Side*(i*109);
            Card(Window,Side*35,-Z*97, Ivory*.68f,Shop,3);
            for(int j:{-1,1})Line(Window+Side*j*39-Z*97,Window+Side*j*39+Z*96,5,Brass);
        }
        Strand(P+Out*252+Z*1178-Side*233,P+Out*252+Z*1178+Side*233,38,30);
        V Edge=P+Z*1181+Out*243;
        Panel(Edge-Side*243,Edge+Side*243,P+Z*1805,P+Z*1805,Pine*.49f);
        for(int j:{-1,1})Line(Edge+Side*(j*243),P+Z*1805,9,Frost);
    }
    Rod(P+Z*1760,P+Z*1900,26,1,Brass);
    Bead(P+Z*1882,27,Honey);
    Stop(P+Z*394,V(242,242,397));
    Lamp(P-X*288+Z*911,3450,647);
}

void Maker::Locomotive(){
    const C Red(.315f,.017f,.017f),Green(.015f,.083f,.071f);
    auto Wheel=[&](V Origin,double Radius,int Dir){
        V D(Dir,0,0);
        Rod(Origin-D*9,Origin+D*9,Radius,Radius,Iron,30);
        Circle(Origin+D*10,Y,Z,Radius-4,4,Brass);
        Circle(Origin+D*10,Y,Z,Radius-11,7,Red);
        for(int j=0;j<12;j++){
            double A=j*PI/6;
            Line(Origin+D*9,Origin+D*9+(Y*FMath::Cos(A)+Z*FMath::Sin(A))*(Radius-9),3.9,Red);
        }
        Rod(Origin,Origin+D*17,17,14,Brass,16);
        Bead(Origin+D*17,10,Iron,Plain);
    };
    Box(Z*92,216,842,33,Coal);
    Box(Z*114,233,850,12,Red);
    Box(Z*122,239,854,5,Brass);
    Rod(V(0,-133,202),V(0,361,202),84,84,Green,32);
    for(int y=-139;y<=350;y+=54) Circle(V(0,y,202),X,Z,85,3,Brass);
    Rod(V(0,327,202),V(0,389,202),89,89,Coal,32);
    Rod(V(0,390,202),V(0,402,202),89,1,Iron,32);
    Circle(V(0,391,202),X,Z,78,6,Brass);
    Rod(V(0,400,202),V(0,408,202),26,24,Red,16);
    Rod(V(0,319,263),V(0,319,368),37,24,Iron,18);
    Rod(V(0,319,354),V(0,319,381),29,49,Iron,18);
    Rod(V(0,319,381),V(0,319,388),50,50,Brass,18);
    Rod(V(0,65,274),V(0,65,325),34,27,Brass,18);
    Rod(V(0,65,325),V(0,65,340),28,0,Brass,18);
    Rod(V(0,371,280),V(0,371,311),9,9,Brass);
    Rod(V(0,357,311),V(0,397,311),22,22,Brass);
    Rod(V(0,397,311),V(0,403,311),18,0,Honey,18,Bulb);
    Box(V(0,-271,216),228,280,186,Green);
    Box(V(0,-271,323),269,315,22,Iron);
    Box(V(0,-271,337),267,311,13,Frost);
    for(int s:{-1,1}){
        for(double h:{147.,194.,287.,310.})Box(V(s*116,-270,h),7,270,4,Brass);
        for(double y:{-348.,-256.,-173.})
            Card(V(117*s,y,243),-s*Y*34,-Z*41,Ivory,Shop,3);
        for(double y:{-273.,-97.,79.})Wheel(V(96*s,y,70),70,s);
        for(double y:{226.,336.})Wheel(V(98*s,y,48),48,s);
        Box(V(127*s,-40,71),8,494,14,Brass);
        for(double y:{-273.,-97.,79.})Bead(V(133*s,y,71),12,Iron,Plain);
        Box(V(104*s,258,97),37,149,54,Iron);
        Line(V(87*s,-125,215),V(87*s,288,215),3.5,Brass);
        Line(V(87*s,288,215),V(87*s,288,124),3.5,Brass);
        Strand(V(124*s,-419,141),V(124*s,415,141),19,55);
    }
    for(int i=1;i<4;i++){
        double y=-904.*i;
        const C Body=i==2?Green:Red;
        Box(V(0,y,103),231,868,34,Coal);
        Box(V(0,y,208),224,846,184,Body);
        Box(V(0,y,307),249,876,27,Iron);
        Box(V(0,y,323),245,875,13,Frost);
        for(int s:{-1,1}){
            for(int j=-4;j<=4;j++){
                double yy=y+j*90;
                Card(V(s*115,yy,228),-s*Y*36,-Z*48, Ivory*.8f,Shop,3);
                Box(V(s*117,yy+41,211),6,6,169,Brass);
            }
            for(int j:{-1,1}){
                for(double d:{-54.,54.})Wheel(V(96*s,y+j*279+d,48),48,s);
                Strand(V(119*s,y+j*401,299),V(119*s,y,299),26,24);
            }
            for(double h:{133.,168.,279.})Box(V(s*116,y,h),8,839,3,Brass);
        }
        Box(V(0,y+452,102),46,78,23,Iron);
    }
}

void Maker::Workshop(){
    // The full-sized walls, spools and enormous adjustable lamp sit beyond the
    // model's varnished table edge. Each card is independently visible in depth.
    V Centre(1760,0,0);
    // Close the workshop over the diorama. The cornice hides the meeting
    // edges of the four vaulted window bays, even from the tabletop camera.
    const C Walnut(.17f,.115f,.143f);
    for(int j=-5;j<=5;j++){
        V Crossbeam=Centre+X*(j*3410)+Z*11280;
        for(int k=-3;k<=3;k++)
            Card(Crossbeam+Y*(k*5430),X*1711,-Y*2720,Walnut,Timber,1);
        Block(Crossbeam-Z*239,X*184,Y*18950,Z*299,Walnut,Timber,1);
        Block(Crossbeam-Z*576,X*234,Y*18950,Z*62,Walnut,Timber,1);
        Block(Crossbeam-Z*637,X*194,Y*18950,Z*12,Brass*.25f);
    }
    for(int i=0;i<4;i++){
        V D=i==0?X:i==1?Y:i==2?-X:-Y, U=Z^D;
        Card(Centre+D*18600+Z*3550,U*18610,-Z*7770,Frost,Room);
        V Fascia=Centre+D*18200+Z*10960;
        Block(Fascia,D*543,U*18750,Z*583,Walnut,Timber,1);
        Block(Fascia-Z*371,D*884,U*18811,Z*122,Walnut*1.7f,Timber,1);
        Block(Fascia-Z*526,D*893,U*18837,Z*58,Brass*.32f);
        for(int post=-6;post<=6;post++){
            const V Pole=Fascia+U*(post*2850);
            Line(Pole-D*37-Z*1660,Pole-D*1810-Z*141,124,Walnut);
            if(post==6)continue;
            const V Wire=Pole-D*870-Z*794;
            V Tail=Wire;
            for(int j=1;j<=17;j++){
                V Q=Wire+U*(2850.*j/17.)-Z*(961.*FMath::Sin(PI*j/17.));
                Line(Tail,Q,11.,Iron);
                Bead(Q-Z*23,37,j%3?Honey:Ivory);
                Tail=Q;
            }
        }
        V Shelf=Centre+D*13000;
        for(int n:{-1,1})for(int j=0;j<7;++j){
            double W=Range(430,981),H=Range(4650,8370);
            V Base=Shelf+U*(n*(6500+843*j))-Z*3120;
            Block(Base+Z*(H*.5),D*1251,U*(W*.484),Z*(H*.5),Oak*Range(.3,1.6));
            for(double hh:{.15,.28,.33,.87,.91})Block(Base+Z*(H*hh),D*1294,U*(W*.495),Z*24,Brass*.6f);
        }
        for(int j=0;j<3;j++)Strand(Shelf+U*(j*7200-10800)+Z*4225,Shelf+U*(j*7200-3600)+Z*4225,1570.,21);
    }
    // The same brass lamp is a tiny fixture when you pull back and the
    // brightest object in the room when you look up from the snow.
    V Foot(5500,3210,-220);
    Rod(Foot,Foot+Z*885,941,702,Iron,36);
    Rod(Foot+Z*879,Foot+Z*985,767,234,Brass,36);
    const V Hinge(6840,4210,3720),Cap(3900,1770,3880),Bottom=Cap-Z*1020;
    for(int k:{-1,1}){
        Line(Foot+Z*922+Y*k*169,Hinge+Y*k*169,57,Iron);
        Line(Hinge+Y*k*169,Cap+Y*k*169,43,Brass);
    }
    Rod(Hinge-Y*287,Hinge+Y*287,220,220,Brass,22);
    Rod(Cap+Z*306,Cap-Z*32,215,322,Iron,28);
    Rod(Cap,Bottom,302,1031,Pine*.4f,42);
    Rod(Cap-Z*11,Bottom-Z*2,295,1016,Brass,42);
    Circle(Bottom,X,Y,1032,23,Brass,48);
    Rod(Cap-Z*296,Bottom-Z*90,215,324,Honey,24,Bulb);
    Rod(Bottom-Z*90,Bottom-Z*261,324,1,Ivory,24,Bulb);
    for(int i=0;i<8;i++){
        V Base(-850+Range(-1550,225),i%2?3820.:-3960.,-129);
        Base.X+=i*1033;
        double h=Range(980,2062);
        Rod(Base,Base+Z*h,481,481,i%2?Ruby:Pine,32);
        for(double v:{0.,h})Rod(Base+Z*v,Base+Z*(v+130),596,596,Oak,32);
        for(int j=0;j<32;j++){
            const V A=X*FMath::Cos(j*PI/16.)+Y*FMath::Sin(j*PI/16.);
            const V D=X*FMath::Cos((j+1)*PI/16.)+Y*FMath::Sin((j+1)*PI/16.);
            V Mid=Base+Z*(h+129);
            Panel(Mid+A*82,Mid+D*82,Mid+D*596,Mid+A*596,Oak);
            Panel(Mid+A*134,Mid+D*134,Mid+D*451,Mid+A*451,Ivory*.47f);
        }
        for(double v=110;v<h;v+=59)Circle(Base+Z*v,X,Y,486,5,Brass*.48f,24);
    }
}
} // namespace DisplayArt
