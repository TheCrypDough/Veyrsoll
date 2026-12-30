#include "Residents.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

namespace DisplayArt {
namespace {
constexpr int Eyes[2][2][9]={
    {{33,246,161,160,159,158,157,173,133},{33,7,163,144,145,153,154,155,133}},
    {{362,398,384,385,386,387,388,466,263},{362,382,381,380,374,373,390,249,263}}
};
constexpr int Mouth[2][11]={
    {78,191,80,81,82,13,312,311,310,415,308},
    {78,95,88,178,87,14,317,402,318,324,308}
};
constexpr int EyeBase=478;
constexpr int EdgeBase=496;
constexpr int LinerCount=6;
void Insert(TArray<int32>& List,int A,int D,int E){
    if(A!=D&&D!=E&&E!=A)List.Append({A,E,D});
}
void Arc(TArray<int32>& Index,const int* Upper,const int* Lower,int Count){
    for(int i=0;i<Count-1;i++){
        Insert(Index,Upper[i],Upper[i+1],Lower[i+1]);
        Insert(Index,Upper[i],Lower[i+1],Lower[i]);
    }
}
}
bool Census::Read(){
    FString Source;
    TSharedPtr<FJsonObject> Data;
    const FString Path=FPaths::ProjectDir()/TEXT("Resources/Cast/Residents.json");
    if(!FFileHelper::LoadFileToString(Source,*Path)||
        !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Source),Data)||!Data.IsValid())return false;
    TArray<int32> Border;
    for(auto& Vtx:Data->GetArrayField(TEXT("topology")))Triangles.Add(int(Vtx->AsNumber()));
    for(auto& Vtx:Data->GetArrayField(TEXT("oval")))Border.Add(int(Vtx->AsNumber()));
    if(Border.Num()!=36||Triangles.Num()!=2556)return false;
    for(int n:Triangles)if(n<0||n>=468)return false;
    for(int n:Border)if(n<0||n>=468)return false;
    for(int k=0;k<2;k++){
        int Iris[9];
        for(int i=0;i<9;i++)Iris[i]=EyeBase+k*9+i;
        Arc(Triangles,Eyes[k][0],Iris,9);
        Arc(Triangles,Iris,Eyes[k][1],9);
    }
    Arc(Triangles,Mouth[0],Mouth[1],11);
    for(int ring=0;ring<LinerCount;ring++){
        for(int i=0;i<Border.Num();i++){
            const int j=(i+1)%Border.Num(),base=EdgeBase+ring*Border.Num();
            const int a=ring?base-Border.Num()+i:Border[i], b=ring?base-Border.Num()+j:Border[j];
            Insert(Triangles,a,base+i,base+j);
            Insert(Triangles,a,base+j,b);
        }
    }
    const auto& Items=Data->GetObjectField(TEXT("faces"));
    Faces.Reserve(28);
    for(int id=0;id<28;id++){
        auto Key=FString::FromInt(id);
        if(!Items->HasField(Key))return false;
        const auto& Item=Items->GetArrayField(Key);
        if(Item.Num()!=2)return false;
        const auto& Table=Item[1]->AsArray();
        if(Table.Num()!=478*3)return false;
        const FString Sheet=Item[0]->AsString();
        FaceFit& Fit=Faces.Add(id);
        Fit.Stock=Sheet==TEXT("Principals")?Master:Sheet==TEXT("Sitters")?Sitter:Local;
        const double Aspect=Fit.Stock==Master?2.:Fit.Stock==Sitter?1.:1122./1402.;
        TArray<V>& P=Fit.Neutral;
        TArray<UV>& T=Fit.Map;
        for(int i=0;i<478;i++){
            auto At=[&](int offset){return Table[i*3+offset]->AsNumber()/65535.;};
            P.Emplace(At(0),-At(1)/Aspect,-At(2));
            T.Emplace(At(0),At(1));
        }
        const V Up=(P[10]-P[152]).GetSafeNormal(),Front=((P[454]-P[234])^Up).GetSafeNormal(),Side=Up^Front;
        const V Centre=(P[10]+P[152])*.5,Tragus=(P[234]+P[454])*.5,Chin=P[152];
        const bool Imp=id==2||id==7||id==13||id==23;
        const double K=19.25/FMath::Max(.001,(P[10]-Chin).Size());
        const double Breadth=K*.7+.3*(Imp?19.8:16.4)/FMath::Max(.001,(P[454]-P[234]).Size());
        for(auto& Q:P){
            Q=V(-K*FVector::DotProduct(Front,Q-Tragus)*.953,
                Breadth*FVector::DotProduct(Side,Q-Centre),K*FVector::DotProduct(Up,Q-Chin));
            if(Imp){
                const double Beak=FMath::Exp(-FMath::Square((Q.Z-8.3)/3.)-FMath::Square(Q.Y/2.8));
                Q.X-=Beak*(id==23?4.4:2.1);
                Q.Z-=Beak*.89;
            }
        }
        for(int k=0;k<2;k++)for(int i=0;i<9;i++){
            const int a=Eyes[k][0][i],b=Eyes[k][1][i];
            const V Mid=(P[a]+P[b])*.5-X*(.105*FMath::Sin(PI*i/8.));
            const UV I=(T[a]+T[b])*.5;
            P.Add(Mid);
            T.Add(I);
        }
        // The fit ends on the temples. Continue the skin around the jaw,
        // under the chin and into the hairline instead of leaving an open mask.
        Fit.Outline=Border;
        for(int ring=0;ring<LinerCount;ring++){
            const double t=(ring+1.)/LinerCount;
            for(int b:Border){
                const V Q=P[b];
                const double dz=FMath::Clamp((Q.Z-10)/10.,-1.,1.);
                const V Rear(8.9-2.*dz*dz,Q.Y*.31,12.2+dz*6.7);
                V Mid(3.6,Q.Y*1.23,12.5+dz*(dz<0?12.8:10.4));
                Mid.Z+=Q.Z<4.?-2.3:0.;
                V Next=FMath::Lerp(FMath::Lerp(Q,Mid,t),FMath::Lerp(Mid,Rear,t),t);
                UV I=FMath::Lerp(T[b],T[Q.Y<0?93:323],.7*t);
                const double Scalp=FMath::Clamp((Q.Z-12.4)/4.4,0.,1.);
                if(Scalp>0.){
                    // Roll the forehead over the crown. Preserve the fine wisps
                    // and the natural break in each sitter's hairline.
                    const V Crown=V(Q.X+(10.1-Q.X)*FMath::Pow(t,3.4),
                                    Q.Y*(1.+.17*FMath::Sin(t*PI)-.29*t*t),
                                    Q.Z+5.12*FMath::Sin(t*PI*.96));
                    Next=FMath::Lerp(Next,Crown,Scalp);
                    const int Rows=Fit.Stock==Master?1:Fit.Stock==Sitter?3:5;
                    const double Top=FMath::FloorToDouble(T[1].Y*Rows)/Rows+.002;
                    const double CurrentY=FMath::Max(Top,T[b].Y-(T[152].Y-T[10].Y)*t*.67);
                    I=FMath::Lerp(I,UV(T[b].X,CurrentY),Scalp);
                }
                P.Add(Next);
                T.Add(I);
            }
        }
    }
    return Faces.Num()==28;
}
void FaceFit::Apply(Maker& B){
    auto& S=B.Sections[Stock];
    S.Points=Neutral;
    S.Tex=Map;
    S.Normals.Init(V::ZeroVector,Neutral.Num());
    for(int i=0;i<S.Indices.Num();i+=3){
        const int a=S.Indices[i],b=S.Indices[i+1],d=S.Indices[i+2];
        const V N=((Neutral[d]-Neutral[a])^(Neutral[b]-Neutral[a])).GetSafeNormal();
        S.Normals[a]+=N;S.Normals[b]+=N;S.Normals[d]+=N;
    }
    for(int i=0;i<Neutral.Num();i++){
        auto& N=S.Normals[i];
        if(!N.Normalize())N=-X;
        V Tan=(Z^N).GetSafeNormal();
        if(Tan.IsNearlyZero())Tan=Y;
        // Image right follows +Y. Texture space V goes down.
        S.Tangents.Add(FProcMeshTangent(-Tan,false));
        float Tone=i<EdgeBase?1.f:1.f-.1f*float(1+(i-EdgeBase)/36);
        S.Colors.Emplace(Tone,Tone,Tone,1);
    }
}
void FaceFit::Expression(UProceduralMeshComponent& Mesh,double Blink,double Word,double Smile)const{
    TArray<V> P=Neutral;
    for(int k=0;k<2;k++)for(int i=1;i<8;i++){
        const int a=Eyes[k][0][i],b=Eyes[k][1][i],m=EyeBase+k*9+i;
        const V Closed=FMath::Lerp(Neutral[a],Neutral[b],.82)-X*.09;
        P[a]=FMath::Lerp(Neutral[a],Closed+Z*.007,Blink);
        P[b]=FMath::Lerp(Neutral[b],Closed-Z*.007,Blink);
        P[m]=FMath::Lerp(Neutral[m],Closed,Blink);
    }
    for(int i=0;i<468;i++){
        const V Q=Neutral[i];
        const double Lower=FMath::Clamp((Neutral[14].Z-Q.Z+.91)/1.1,0.,1.)*FMath::Clamp(-Q.X*.14,0.,1.);
        P[i].Z-=Lower*Word*.56;
        P[i].X+=Lower*Word*.23;
        const double Corner=FMath::Exp(-FMath::Square((FMath::Abs(Q.Y)-3.)/2.2)-FMath::Square((Q.Z-4.9)/2.1));
        P[i]+=V(.15,Q.Y*.065,.48)*Corner*Smile;
    }
    TArray<V> N;
    TArray<C> Colour;
    TArray<FProcMeshTangent> Tangents;
    TArray<UV> UVs;
    Mesh.UpdateMeshSection_LinearColor(Stock,P,N,UVs,Colour,Tangents,false);
}
namespace {
void Lock(Maker& B,V Root,V Centre,V Tip,double Width,double Twist,C Hue){
    V PrevA=Root,PrevB=Root;
    for(int i=0;i<=10;i++){
        const double t=i/10.;
        const V P=FMath::Lerp(FMath::Lerp(Root,Centre,t),FMath::Lerp(Centre,Tip,t),t);
        const V Down=FMath::Lerp(Centre-Root,Tip-Centre,t).GetSafeNormal();
        V Side=(X^Down).GetSafeNormal();
        if(Side.IsNearlyZero())Side=Y;
        const double a=Twist+FMath::Sin(t*6.28)*.5;
        const V D=Width*(Side*FMath::Cos(a)+(Side^Down)*FMath::Sin(a))*(1.-.42*t);
        const V T=P-D,R=P+D;
        if(i){
            B.Panel(PrevA,PrevB,R,T,Hue,Hair);
            B.LastUV(Hair,UV(.01,t-.1),UV(.99,t-.1),UV(.99,t),UV(.01,t));
        }
        PrevA=T;PrevB=R;
    }
}
}
void Citizen::Features(Maker& B,Census& People){
    if(!Fit)return;
    B.Sections[Fit->Stock].Indices=People.Triangles;
    Fit->Apply(B);
    Face.Join(B,Neck.Part,V::ZeroVector);
    const auto& P=Fit->Neutral;
    const bool Red=Id==27||Id==4, White=Id==25||Id==2||Id==12||Id==14||Id==20||Id==22;
    const bool Blonde=Id==1||Id==8||Id==9||Id==23;
    const C Hue=White?C(.93f,.98f,1.14f):Red?C(.67f,.255f,.102f):Blonde?C(.96f,.81f,.68f):C(.104f,.083f,.067f);
    const C Skin=Goblin()?C(.51f,.39f,.21f):Id==0||Id==6||Id==21?C(.28f,.123f,.075f):C(.68f,.39f,.28f);
    // Match the throat to this sitter, fading below the jaw. A raised
    // sternomastoid on either side catches window light during a head turn.
    const int Start=B.Sections[Fit->Stock].Points.Num();
    Cut(B,{{-11.,10.44,10.21,1.77},{-8.15,8.65,8.27,1.56},{-6.34,6.23,6.62,1.58},
        {-4.4,5.61,5.83,1.85},{-2.31,5.34,5.32,1.78},{-.7,5.71,5.4,1.4},{1.18,6.43,5.93,.27},
        {3.97,6.37,6.27,.22}},Frost,0,1,28,Fit->Stock);
    auto& NeckMesh=B.Sections[Fit->Stock];
    const UV Jaw=Fit->Map[152],Temple=Fit->Map[10];
    const double TextureHeight=Jaw.Y-Temple.Y;
    const UV Patch=Fit->Map[Id%2?205:425];
    for(int j=Start;j<NeckMesh.Points.Num();j++){
        auto& Q=NeckMesh.Points[j];
        const double band=FMath::Exp(-FMath::Square((FMath::Abs(Q.Y)-3.-.31*Q.Z)/1.13));
        Q.X-=band*.48;
        Q.X-=.39*FMath::Exp(-FMath::Square(Q.Y/1.55)-FMath::Square((Q.Z+2.)/1.1));
        const double s=FMath::Clamp((Q.Z+5.)/9.,0.,1.);
        NeckMesh.Tex[j]=Fit->Stock==Master?
            UV(Jaw.X+Q.Y*TextureHeight*.016, FMath::Min(.965,Jaw.Y+.011-Q.Z*TextureHeight*.019)):
            UV(Patch.X+Q.Y*TextureHeight*.0031,Patch.Y+Q.Z*TextureHeight*.0029);
        NeckMesh.Colors[j]=C(.92f,.87f,.8f)*float(.61-.39*s+.051*band);
    }
    Cut(B,{{3,3.1,4.3,5.2},{7,5.5,7.4,4.1},{13,6.9,8.05,3.7},{17,7.6,8.5,2.3},
        {19.9,8.19,7.15,1.65},{22.7,5.,4.55,1.36},{23.5,.25,.25,1}},Hue,1);
    // Hairline set from the same landmarks as the face, including high temples.
    for(int i=0;i<24;i++){
        const double a=2*PI*i/24.;
        const V D(FMath::Cos(a),FMath::Sin(a),0);
        V Crown=V(1,0,22.1)+D*B.Range(.04,2.8);
        const V Curve=V(1,0,24.6)+D*13.4;
        const double Length=FMath::Clamp(3.+D.X*10,0.,10.);
        V Wisp=V(1,0,18.95-Length)+D*(D.X<-.69?9.4:9.07);
        Lock(B,Crown,Curve,Wisp,5.3,a*.76,Hue*float(B.Range(.68,1.17)));
    }
    for(int s:{-1,1}){
        const V Ear=P[s<0?234:454]+V(1.3,s*.35,-1.1);
        double Reach=Elf()?5.7:Goblin()?8.4:1.43;
        Cut(B,{{-2.9,.4,.49},{-1,1.3,1.02,0,s*.39},{1.3,1.6,1.23,0,s*.85},
            {2.6,1.53,1.1,.5,s*Reach*.45},{3.3+Reach*.47,.12,.12,1.3,s*Reach}},Skin,0,1,14,Plain,Ear);
        if(Id==27||Elf()){
            B.Circle(Ear-Z*3.31,X,Z,1.03,.14,Brass,12);
            B.Globe(Ear-Z*4.7,.42,Ice,Alloy,0,8);
        }
        for(int j=0;j<12;j++){
            const double h=B.Range(-2.6,5.);
            const double r=FMath::Abs(P[234].Y);
            V T(h,r*s*.73,20.3);
            V Bend(h-3.1,s*(r+4.1),15.8);
            const double TipZ=(Id==27||Slender())?B.Range(-1.4,9.):B.Range(6.,11.7);
            V Wisp(h+.2,s*(r+.4),TipZ);
            Lock(B,T,Bend,Wisp,B.Range(2.9,5.2),B.Range(-1.,1.),Hue*float(B.Range(.57,1.1)));
        }
        if(!Goblin()&&Id!=25&&Id!=10&&Id!=0){
            for(int i=0;i<14;i++){
                const double f=(i+.28)/14.;
                const double y=(f*6.75+.42)*s;
                const double d=f*f;
                Lock(B,V(-7.95+d*2.08,y,20.39-d*2.25),
                    V(-8.83+d*5.,y+s*3.2,25.42-d*2.71),V(-.71+d*4.,y+s*2.7,23.25-d*4.),
                    B.Range(1.38,2.82),B.Range(-.65,.65),Hue*float(B.Range(.61,1.12)));
            }
        }
        if(Id==27){
            for(int j=0;j<11;j++){
                Lock(B,V(.7,3*s,22.7),V(-11,9.6*s,23.+B.Range(-2,2)),V(-7.5,s*7.18,B.Range(12.9,18.)),
                    B.Range(2.55,4.4),B.Range(-.66,1.26),Hue*float(B.Range(.72,1.23)));
            }
            for(int j=0;j<4;j++){
                const double y=4.1+.5*j;
                Lock(B,V(-7.88,y*s,21.6),V(-9.6,(y+.87)*s,18.5),V(-7.92,(y+1.28)*s,14.+j*.81),
                    .71+j*.14,j*.97,Hue*1.02f);
            }
            for(int j=0;j<7;j++){
                const double x=-6.8-.55*j;
                Lock(B,V(-3,s*7,18.),V(x,s*9.43,12.),V(x+2.,s*8.65,3.-j),
                    1.24,j*.91,Hue*1.05f);
            }
        }
    }
    if(Id==27||Id==15||Id==19||Id==1){
        for(int j=0;j<22;j++){
            double a=j*2.*PI/22;
            V D(FMath::Cos(a),FMath::Sin(a),0);
            Lock(B,V(6,0,21)+D*3,V(10,0,21)+D*8,V(10,0,13.2)+D*2.,4.,a,Hue);
        }
        B.Line(V(7,-10,17),V(12,9,21),.24,Brass);
        B.Globe(V(12,9,21),1.,Ivory,Alloy,2);
    }else if(Id==25||Id==0||Id==10){
        // A turned-up leather visor, a silk band and a conductor's brooch.
        Cut(B,{{17.8,9.9,9.4,.8},{18.5,10.6,10,.74},{21,10.7,10,.5},
            {23.9,13.32,12.15,-.5},{25.1,13.19,12.08,-.72},{25.9,10.3,9.1,-1.2},{26.2,.01,.01}},
            Frost,2,8,32);
        Cut(B,{{18.,10.7,10.1,.7},{19.7,10.9,10.1,.72}},Ivory,3);
        Cut(B,{{17.18,6.8,9.8,-8.4},{17.7,6.98,9.96,-8.4},{18.18,6.1,9.44,-8.1}},Frost,3);
        B.Circle(V(-11.3,0,22.1),Y,Z,1.67,.35,Brass,18);
        B.Globe(V(-11.7,0,22),.88,Brass);
    }else if(Id%3!=1){
        Cut(B,{{16.9,9.94,9.44,1},{18,11.6,10.5,.9},{20.2,11.7,10.8,1},{22.,10.7,9.22,1},
            {24.9,8.63,7.98,1.7},{27.,6.5,5.3,3},{28.6,.08,.15,6}},Id%2?Frost:Ivory,Id%2?0:2,12,32);
        Cut(B,{{16.7,10,9.86,1},{17.3,12.4,11.2,1},{19.,12.5,11.61,1},{20.9,11.77,11.3,1}},
            White?Frost:Ivory,1);
    }
    Skull.Join(B,Neck.Part,V::ZeroVector);
}
}
