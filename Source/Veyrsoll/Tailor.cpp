#include "Residents.h"

namespace DisplayArt {
void Bone::Join(Maker& B,AActor* Parent,V P,FRotator R){
    Part=B.Bake();
    At=P; Turn=R;
    Part->AttachToActor(Parent,FAttachmentTransformRules::SnapToTargetIncludingScale);
    Part->GetRootComponent()->SetRelativeLocationAndRotation(At,Turn);
}
void Bone::Move(double Pitch,double Yaw,double Roll,V Delta) const{
    if(Part)Part->GetRootComponent()->SetRelativeLocationAndRotation(At+Delta,Turn+FRotator(Pitch,Yaw,Roll));
}
// A swept oval cross-section with individual darts and gathers. Shared ring
// normals avoid a highlight seam down the sleeve. Tile seams sit on the back.
void Cut(Maker& B,std::initializer_list<Loop> Rows,C Tint,int Tile,int Pleats,int Sides,Paint Stock,V Base){
    auto& M=B.Sections[Stock];
    const int BaseIndex=M.Points.Num();
    const int N=int(Rows.size());
    for(int j=0;j<N;j++){
        auto& Row=Rows.begin()[j];
        auto& Prev=Rows.begin()[FMath::Max(0,j-1)];
        auto& Next=Rows.begin()[FMath::Min(N-1,j+1)];
        const double Height=FMath::Max(.001,Next.Height-Prev.Height);
        for(int i=0;i<=Sides;i++){
            const double f=i*1./Sides;
            const double a=f*2*PI;
            const double ca=FMath::Cos(a),sa=FMath::Sin(a);
            const double A=a*Pleats+.15*j;
            const double Rad=1.+Row.Gather*(FMath::Cos(A)+.31*FMath::Cos(3*a+.4)+.3*FMath::Sin(A*2));
            const double Grad=-Pleats*Row.Gather*FMath::Sin(A);
            const V P(Row.Back+Rad*Row.Depth*ca,Row.Side+Rad*Row.Width*sa,Row.Height);
            const V Tangent=V((-sa*Rad+ca*Grad)*Row.Depth,(ca*Rad+sa*Grad)*Row.Width,0).GetSafeNormal();
            const V Rise(Next.Back-Prev.Back+ca*(Next.Depth-Prev.Depth),Next.Side-Prev.Side+sa*(Next.Width-Prev.Width),Height);
            const V Norm=(Tangent^Rise).GetSafeNormal();
            const int32 Id=M.Points.Add(P+Base);
            M.Tex.Add(UV(.5*(Tile%2)+.006+.488*f,.5*(Tile/2)+.006+.488*(1.-j*1./(N-1))));
            M.Tangents.Add(FProcMeshTangent(Tangent,false));
            M.Normals.Add(Norm);
            M.Colors.Add(Tint*float(.97+.03*FMath::Sin(A+11)));
            if(i&&j){
                const int h=Id-Sides-1;
                M.Indices.Append({h-1,Id,h,h-1,Id-1,Id});
            }
        }
    }
    check(M.Points.Num()==BaseIndex+N*(Sides+1));
}
void TailoredGlove(Maker& B,V Wrist,double S,bool Holding){
    // Palm, thumb pad, four fingers, knuckles and hand-sewn cuff, at rest.
    Cut(B,{{-11.,2.9,1.51,-1.3},{-9.1,4.18,2.03,-.7},{-5.2,4.05,2.26,-.5},
        {-2.2,3.5,2.7},{1.6,3.2,2.8},{3.,3.71,3.21}},Frost,3,6,18,Cloth,Wrist);
    for(int i=0;i<4;i++){
        const double U=(i-1.5)*2.02-.52;
        const double L=i==3?5.2:i==1?7.47:6.65;
        const double Curl=Holding?5.54:2.49;
        Cut(B,{{-9-L,.35,.44,.27,-S*Curl},{-8.2-L,1.,1.04,.22,-S*Curl*.92},
            {-9-L*.5,1.06,1.03,.07,-S*Curl*.41},{-9.2,1.13,1.21,0,0},{-8.22,.81,.96}},
            Frost,3,4,10,Cloth,Wrist+X*U);
    }
    Cut(B,{{-10.1,.74,.68,-5.1,-S*2.66},{-9.31,1.4,1.32,-5.08,-S*2.1},
        {-6.63,1.6,1.44,-4.53,-S*1.65},{-4.,1.45,1.68,-3,-S*1.13},{-3.,.88,1.,-2,-S}},
        Frost,3,5,12,Cloth,Wrist);
    for(double z:{-1.2,1.7})B.Line(Wrist+V(-3,S*2.,z),Wrist+V(3.,S*2.,z),.26,Brass);
}
bool Citizen::Goblin()const{return Id==2||Id==7||Id==13||Id==23;}
bool Citizen::Elf()const{return Id==1||Id==5||Id==9||Id==11||Id==16||Id==19||Id==24||Id==26;}
bool Citizen::Slender()const{return Id==27||Id==26||Id==24||Id==1||Id==3||Id==5||Id==8||Id==10||Id==11||Id==15||Id==17||Id==21;}
void Citizen::Dress(Maker& B,Census& People){
    Fit=People.Faces.Find(Id);
    if(!Fit)return;
    Seed=Id*5.913+.741;
    B.Dice.Initialize(7931+Id*17);
    const bool Slim=Slender();
    const bool Seamstress=Id==27;
    const bool LongCoat=Seamstress||Id==26||Id==15||Id==8;
    const int Fabric=Seamstress||Id%3==0?0:2;
    const C Palette[]={Frost,C(.46f,.75f,.82f),C(.76f,.59f,.33f),C(.66f,1.18f,.85f),C(.76f,.43f,.53f)};
    const C Coat=Seamstress||Id==25?Frost:Palette[Id%5];
    const C Trim=Seamstress?C(1.46f,1.25f,1.21f):Id%2?Ivory:Ice;
    Size=Seamstress?.984:Id==25?1.068:Goblin()?.805:B.Range(.927,1.06);
    const double W=Slim?1.:1.13;
    const double Hem=LongCoat?-39.:-14.;
    Root=B.Bake();
    // The torso starts at the pelvis. Both halves of the coat flare around
    // the belt. The apron is edged with a woven double border.
    Cut(B,{{Hem,18.71,25.2*W,1.15,0,.063},{Hem+1.72,19.42,25.52*W,1.,0,.068},
        {Hem+5.,18.9,24.94*W,.9,0,.062},{-3.,15.9,20.8*W,.14,0,.043},{5.,14.1,19.5*W,0,0,.036},
        {12.71,11.91,16.4*W,0,0,.015},{17.,12.4,16.91*W,-.21,0,.019},
        {22.,13.21,17.3*W,-.65,0,.03},{30.9,14.27,19.87*W,-1.3,0,.018},
        {37.,13.6,20.5*W,-1.2,0,.018},{44.,11.,21.7*W,.5,0,.015},
        {47.,10.3,20.6*W,1.,0,.017},{49.6,9.,15.3,1.1},{53.,7.9,9.5,.6}},
        Coat,Fabric,12,44);
    Cut(B,{{11.81,12.29,16.9*W,0},{12.2,13.,17.54*W},{17.1,13.11,17.66*W,-.36},{17.55,12.76,17.*W,-.46}},Frost,3);
    Cut(B,{{Hem-.33,18.9,25.24*W,1.18,0,.056},{Hem+.9,19.88,25.88*W,1.11,0,.069},
        {Hem+5.,19.38,25.33*W,.95,0,.055},{Hem+6.47,18.23,24.*W,.87,0,.04}},Trim,LongCoat?2:1,12,44);
    // Fur collar and folded, hand-wound scarf.
    Cut(B,{{40.2,12.7,21.*W,1.1,0,.05},{45.33,14.8,22.9*W,1.2,0,.028},
        {49.53,14.,19.6*W,1.9,0,.025},{51.,11.33,14.1,2.,0,.03},{51.41,7.7,8.1,2.2}},Trim,1,15,40);
    Cut(B,{{43.7,11.4,12.51,-2,1,.045},{45.1,13.42,14.1,-1,1.36,.022},{46.4,13.12,14.5,-.74,.14,.023},
        {47.8,13.41,13.88,-.74,.34,.033},{52.61,12.18,12.95,-.74,0,.036},{54.11,11.68,11.72,-.38,-.61,.023},
        {55.18,9.49,10.4,-.38,-.69,.018},{55.98,5.3,6.4,-.81}},
        Seamstress?Frost:Ivory,Id==25?0:Fabric,11,38);
    B.Circle(V(-14.6,0,14.6),Y,Z,2.64,.52,Brass,16);
    B.Line(V(-15.1,0,12),V(-15.1,0,17),.3,Brass);
    for(int j=0;j<6;j++){
        const double u=j/5.;
        const V Q=V(-14.47-2.67*FMath::Sin(u*2.66),-.66,18+u*23.3);
        B.Globe(Q,.96,Ivory,Alloy,2,10);
        B.Globe(Q-X*.65,.44,Coal);
        for(int s:{-1,1}){
            V Last=Q;
            for(int n=1;n<=5;n++){
                const double t=n*.2;
                V R=Q+V(2.45*t*t,s*8.3*t,1.52*t-.58*FMath::Sin(t*PI));
                B.Line(Last,R,.164,Brass);
                Last=R;
            }
        }
    }
    if(Seamstress||Id==17||Id==3){
        for(int j=0;j<17;j++){
            auto Row=[&](double t,double v){
                double span=(12.6+6.*v)*t;
                return V(-14.59-5.33*v+4.4*t*t-1.1*FMath::Sin(t*13.)*v,span,11.-v*41.+4.34*v*t*t);
            };
            double a=j/8.5-1.,d=(j+1)/8.5-1.;
            B.Panel(Row(a,0),Row(d,0),Row(d,1),Row(a,1),Frost,Cloth,2);
            B.LastUV(Cloth,{.014+(a+1)*.234,.513},{.014+(d+1)*.234,.513},{.014+(d+1)*.234,.987},{.014+(a+1)*.234,.987});
            B.Line(Row(a,1),Row(d,1),.39,Brass);
        }
        // Buttonhole shears and a pair of gilding brushes.
        for(double y:{12.,15.})B.Circle(V(-10.,y,12.4),Y,Z,1.63,.27,Brass,14);
        for(int s:{-1,1}){
            B.Line(V(-10,13.5+s*1.5,11),V(-13.,13.5-s*1.6,1.6),.36,Brass);
            B.Line(V(-12,-12+s*1.11,10),V(-14,-14+s*1.7,22),.41,Oak);
            B.Rod(V(-14,-14+s*1.7,22),V(-14.44,-14+s*1.7,25.1),.89,.18,Ivory);
        }
    }
    Body.Join(B,Root,Z*90);
    Neck.Join(B,Body.Part,V(-1.27,0,58.22));
    Features(B,People);
    for(int i=0;i<2;i++){
        const int s=i?1:-1;
        Cut(B,{{-43.,6.2,6.41},{-39.7,7.64,7.58,-.41},{-22.,8.84,8.67,-.14,0,.027},
            {-5.,10.1,9.65,0,0,.016},{4.,9.64,9.11}},Ice,3,8,18);
        Thigh[i].Join(B,Root,V(0,s*9.97,88));
        Cut(B,{{-38.5,5.65,5.01},{-33.4,6.71,5.73},{-31.7,6.3,5.39},{-30.4,6.89,5.76},
            {-25.,6.02,5.29,.7},{-19.7,7.64,6.73,1.02},{-10.,8.1,7.53,.6},{-7.5,8.44,7.81,.3},
            {-4.,7.82,6.88},{1.5,6.8,6.21}},Frost,3,8,19);
        Cut(B,{{-9,8.1,7.75,1.},{-6.,8.77,8.01,.54},{-1.,8.59,7.95,.3},{.42,6.3,5.8}},Trim,1,9,18);
        for(int n=0;n<4;n++)B.Globe(V(-3,s*6.61,-12.-n*3.8),.79,Ivory,Alloy,2,8);
        Shin[i].Join(B,Thigh[i].Part,-Z*42);
        Cut(B,{{-7.57,13.4,6.7,-7.63},{-6.,14.2,6.91,-7.6},{-4.,13.8,6.77,-7.51},
            {-1.,13.1,6.13,-6.81},{.45,10.8,5.72,-4.96},{2.,7.1,5.42,-.87},{4.,5.3,5.1}},Frost,3);
        Cut(B,{{-8.,.53,.96,-8.1},{-7.99,14.24,7.1,-7.73},{-6.,14.3,7.21,-7.66}},Coal,0,2,20,Plain);
        Foot[i].Join(B,Shin[i].Part,-Z*38);
        Cut(B,{{-32.6,6.82,6.67,-1.1},{-30.1,7.31,7.5,-.9},{-28.2,7.66,7.84,-.3,0,.071},
            {-26.5,7.7,7.34,0,0,.031},{-14.,8.41,8.11,0,0,.024},{-7.,9.1,8.43,.46,0,.033},
            {.44,9.01,8.82,.22,0,.045},{4.4,7.45,7.31,.2,-s*1.8,.016},{7.3,2.61,3.38,0,-s*3.1}},
            Coat,Fabric,10,22);
        Arm[i].Join(B,Body.Part,V(.22,s*19.57*W,42.9),FRotator(6.,0.,-s*9.));
        Cut(B,{{-27.66,5.15,5.18},{-23.53,5.87,5.88,.11,0,.029},{-13.,6.31,6.48,0,0,.046},
            {-7.54,7.82,7.14,.53,0,.025},{-2,7.62,7.1,.11,0,.014},{2.12,6.62,6.18,0}},
            Coat,Fabric,8,22);
        Cut(B,{{-28.,5.2,5.41},{-26.36,7.,7.1},{-20.53,7.31,7.4},{-19.,6.3,6.64}},Trim,1);
        TailoredGlove(B,V(0,0,-26.43),s,Seamstress);
        Forearm[i].Join(B,Arm[i].Part,-Z*30,FRotator(-21.,0.,s*5.));
    }
    Root->SetActorScale3D(V(Size));
}
void Citizen::Place(V Where,double Direction){
    Anchor=Where;Heading=Direction;
    if(Root)Root->SetActorLocationAndRotation(Anchor,FRotator(0,Heading,0));
}
V Citizen::Eyes() const{
    return Neck.Part?Neck.Part->GetActorTransform().TransformPosition(V(-8,0,12.9)):Anchor+Z*160;
}
void Citizen::Perform(double Age,double Delta,V Listener,bool Full){
    if(!Root||!Fit)return;
    const V Eye=Eyes();
    const double Distance=V::DistSquared(Listener,Eye);
    if(Distance>1700.*1700.&&!Walking&&!Full)return;
    const auto Dir=Root->GetTransform().InverseTransformVectorNoScale(Listener-Eye);
    const bool Aware=Dir.X<-8 && Distance<376.*376.;
    const bool Talking=Age<TalkUntil;
    const bool Attending=Aware||Talking;
    const double t=Age+Seed;
    const double Breath=FMath::Sin(t*2.01);
    const double Yaw=Aware?FMath::RadiansToDegrees(FMath::Atan2(-Dir.Y,-Dir.X)):Working?-14.+8.*Breath:FMath::Sin(t*.6)*10.;
    const double Pitch=Aware?-Dir.Rotation().Pitch:Working?24.+4.*Breath:2.8+2.*Breath;
    auto Approach=[Delta](double a,double b,double w){return FMath::Lerp(a,b,FMath::Clamp(Delta*w,0.,1.));};
    Watch=Approach(Watch,FMath::Clamp(Yaw,-58.,58.),5.4);
    Tilt=Approach(Tilt,FMath::Clamp(Pitch,-22.,32.),5.8);
    Weight=Approach(Weight,Walking?1.:0.,6.);
    Lean=Approach(Lean,Working&&!Attending?1.:0.,4.);
    const double Stride=FMath::Sin(Gait)*Weight,Swing=FMath::Cos(Gait)*Weight;
    const double Rise=.233*Breath-Weight*(1.1+.96*FMath::Cos(2.*Gait));
    Body.Move(-6.*Lean-3.*Weight,Watch*.18-Stride*4.7,1.8*Swing+1.08*FMath::Sin(t*.97),
        V(0,Swing*1.29,Rise));
    Neck.Move(Tilt-6.*Lean+.72*Breath+(Talking?2.26*FMath::Sin(t*7.):0.),Watch*.82+Stride*3.8,
        (Attending?3.1:1.6)*FMath::Sin(t*1.3),V(0,0,.21*Breath));
    for(int i=0;i<2;i++){
        const int s=i?1:-1;
        const double Kick=FMath::Max(0.,s*Swing);
        Thigh[i].Move(-s*Stride*22.-Kick*16.-1.,0,-s*1.1,V(0,s*.33,0));
        Shin[i].Move(Kick*33.+2.3);
        Foot[i].Move(s*Stride*19.-Kick*22.);
        const double Emphasis=Talking?(i?7.:3.)*(1+FMath::Sin(t*4.3)):0.;
        Arm[i].Move(s*Stride*16.-Lean*27.-Emphasis+.82*Breath,-s*Lean*9.,s*(1.34*Breath+3.6)-s*Lean*6.);
        Forearm[i].Move(-Lean*(i?40.:51.)+2.*Breath+Lean*6.*FMath::Sin(t*5.4+s*.31)-Emphasis*2.1,
            -s*(Lean*23.+Emphasis*1.25),s*Lean*3.);
    }
    if(!Face.Part||(!Full&&Distance>617.*617.)||Age<NextSkin)return;
    if(Age>NextBlink){
        LastBlink=Age;
        NextBlink=Age+2.57+1.4*FMath::Sin(t*2.21);
    }
    const double Interval=FMath::Clamp((Age-LastBlink)/.179,0.,1.);
    const double Close=FMath::Square(FMath::Sin(PI*Interval));
    const double Word=Talking?.5+.34*FMath::Sin(t*28.)+.15*FMath::Cos(t*39.):0.;
    auto* Mesh=CastChecked<UProceduralMeshComponent>(Face.Part->GetRootComponent());
    Fit->Expression(*Mesh,Close,Word,Talking?.89:Aware?.57:.1);
    NextSkin=Age+(Interval<1.||Talking?.023:.123);
}
}
