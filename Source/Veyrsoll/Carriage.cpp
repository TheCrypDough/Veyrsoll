#include "Maskhouse.h"
#include "Components/BoxComponent.h"
#include "Components/LightComponent.h"
#include "Components/PointLightComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraComponent.h"

void FMaskhouse::Handwork(DisplayArt::Maker& B){
    using namespace DisplayArt;
    // This is the player's actual pair of hands, built at centimetre scale.
    // Each cuff follows a different arc under the plinth and fingers wrap up.
    B.Group=nullptr;
    for(int s:{-1,1}){
        const V Heel(-7,12.67*s,-1.);
        auto Skin=[&](std::initializer_list<Loop> Rows,V Base,int Tile){
            Cut(B,Rows,Frost,Tile,8,24,Cloth,Base);
        };
        Skin({{-32.,10.6,10.85,-24,11.*s, .05},{-20,9.22,9.6,-14.,8.*s,.049},
            {-16,8.6,8.9,-10.,6.*s,.032},{-13,8.21,8.71,-8,5.*s,.026},
            {-8,7.81,7.5,-4,2.1*s,.037},{-5,5.1,5.4,-2,1.*s}},Heel,2);
        Skin({{-13.1,8.21,8.77,-8.,5.*s},{-11.,9.81,9.3,-6.2,3.*s,.04},
            {-7.6,8.94,8.49,-4,2.1*s,.033},{-6.1,7.02,7.65,-3.3,2.*s},
            {-5.5,4.,4.,-3.,1.*s}},Heel,1);
        Skin({{-8.,4.9,4.89,-3.,s*1.47},{-5.,5.11,5.06,-1.4,s*.91},{-2.,6.9,4.71,.2,0},
            {-.4,7.98,4.9,2.,-.41*s},{1.21,7.62,4.3,2.2,-.6*s},{1.69,4.12,2.71,1.11}},
            Heel,3);
        B.Line(Heel+V(-5.,2*s,-5),Heel+V(-3.,-2*s,-5),.49,Brass);
        auto Finger=[&](V A,V D,V E,V F,double R){
            auto Ring=[&](V P,double J){B.Globe(P,J,Frost,Cloth,3,14);};
            auto Grip=[&](V P,V Q,double J,double K){
                const V Axis=(Q-P).GetSafeNormal(),U=(Axis^Y).GetSafeNormal(),Side=Axis^U;
                for(int n=0;n<14;n++){
                    auto Point=[&](int a){return U*FMath::Cos(a*PI/7.)+Side*FMath::Sin(a*PI/7.);};
                    V L=Point(n),G=Point(n+1);
                    B.Panel(P+G*J,Q+G*K,Q+L*K,P+L*J,Frost,Cloth,3);
                }
            };
            Grip(A,D,R*1.24,R);Ring(D,R);
            Grip(D,E,R,R*.92);Ring(E,R*.93);
            Grip(E,F,R*.9,R*.84);Ring(F,R*.84);
        };
        for(int n=0;n<4;n++){
            const double a=-7.98+n*3.71;
            const V Curl(a,s*15.11,0.);
            Finger(Curl+V(0,-s*4,-2.5),Curl+V(.39,s*.1,.93),Curl+V(.67,-s*.1,4.13),
                Curl+V(1.02,-s*(n==3?1.81:1.19),6.63+n*.34),1.68-n*.09);
        }
        Finger(V(-12.,s*12,-2.3),V(-15.,s*12.8,1.),V(-15.,s*9.8,4.12),V(-14.1,s*6.89,5.8),2.16);
        B.Line(V(-14.1,8.32*s,-7),V(-15.2,10.71*s,-7),.38,Brass);
    }
    Gloves=B.Bake(V::ZeroVector,false);
    Layers(Gloves,false);
    for(int s:{-1,1}){
        B.Line(V(s*287,-10,9),V(s*287,623,9),3.61,Aqua);
        B.Line(V(287*s,-10,9),V(287*s,-10,67),2.4,Brass);
        B.Globe(V(287*s,-10,73),7.,Honey,Bulb);
    }
    B.Line(V(-287,623,9),V(287,623,9),3.61,Aqua);
    B.Line(V(-287,-10,9),V(287,-10,9),3.61,Aqua);
    Parcel=B.Bake(V::ZeroVector,false);
    Layers(Parcel,false);
}
void FMaskhouse::Build(AWinterWalk& W,FVillage& Town){
    using namespace DisplayArt;
    Maker B(W.GetWorld(),&W);
    Landscape(B);
    House=B.Bake();
    Layout(B);
    Interior(B);
    Decorate(B,false);Decorate(B,true);
    B.Group=nullptr;
    auto& Yssa=Town.Add(W,27,Plot(0)+V(-51,166,278),-90);
    Yssa.Working=true;
    Yssa.Root->AttachToActor(House,FAttachmentTransformRules::KeepRelativeTransform);
    Yssa.Root->SetActorRelativeLocation(V(-51,166,278));
    Resident=&Yssa;
    Handwork(B);
    TArray<AActor*> All;
    House->GetAttachedActors(All,true,true);
    for(auto* A:All){
        if(Cast<UBoxComponent>(A->GetRootComponent())||Cast<ULightComponent>(A->GetRootComponent()))Solids.Add(A);
    }
    Recall(W);
    UE_LOG(LogTemp,Display,TEXT("VEYS_HOUSE structure=%d pieces=%d owner=Yssavet order=Q1"),Solids.Num(),All.Num());
}
void FMaskhouse::Fold(bool Lifted){
    using namespace DisplayArt;
    if(Miniature==Lifted)return;
    Miniature=Lifted;
    for(auto* A:Solids){
        if(auto* Lamp=Cast<ULightComponent>(A->GetRootComponent()))Lamp->SetVisibility(!Lifted);
        else A->SetActorEnableCollision(!Lifted);
    }
    // Occupant and unfinished work travel with the shop. No collision can
    // remain at the old address, or in the carrier's own camera space.
    for(int i=0;i<2;i++){
        Open[i]=0;
        Doors[i]->SetActorRelativeRotation(FRotator::ZeroRotator);
    }
    Layers(Gloves,Carrying);
    Layers(Parcel,false);
}
void FMaskhouse::Seat(int To){
    SiteId=To;
    InTransit=Carrying=false;
    Target=-1;
    Fold(false);
    House->SetActorTransform(FTransform(FRotator::ZeroRotator,Plot(To),FVector::OneVector),false,nullptr,ETeleportType::TeleportPhysics);
}
void FMaskhouse::Refinish(int Look){
    Style=Look==1?1:0;
    DisplayArt::Layers(Coats[0],!Style);
    DisplayArt::Layers(Coats[1],Style!=0);
}
void FMaskhouse::Recall(AWinterWalk& W){
    using namespace DisplayArt;
    Seat(W.Notebook?W.Notebook->Address:0);
    Refinish(W.Notebook?W.Notebook->Finish:0);
    const bool Sold=W.Notebook&&W.Notebook->Order>0;
    Faceplate->SetActorRelativeLocation(Sold?V(-153,183,123):V(-57,251,401));
    Faceplate->SetActorRelativeRotation(Sold?FRotator(0,180,0):FRotator(0,0,-18));
}
void FMaskhouse::Label(AWinterWalk& W,const FString& Text,Action Take){
    Active=Take;
    W.Hint=Text;
}
void FMaskhouse::Think(AWinterWalk& W,float Delta,FVector P){
    using namespace DisplayArt;
    auto* PC=W.GetWorld()->GetFirstPlayerController();
    auto* Hero=PC?Cast<AWinterGuest>(PC->GetPawn()):nullptr;
    if(!Hero||!House)return;
    const auto& Page=*W.Notebook;
    const V Q=P-Plot(SiteId);
    const bool Indoor=Occupied(P,SiteId);
    const V Eye=Hero->Lens->GetComponentLocation();
    const FRotator Rotation=PC->GetControlRotation();
    Active=None;
    if(Carrying){
        const double T=FMath::Clamp((W.Time-Picked)/1.07,0.,1.);
        const double Ease=T*T*(3.-2.*T);
        const double Bob=W.bHeadMotion?.36*FMath::Sin(Hero->Steps*PI):0.;
        const double Inspect=FMath::Clamp((79.-Hero->Lens->FieldOfView)/37.,0.,1.);
        const double Reach=73.+48.*Inspect;
        const V Pivot=Eye+Rotation.RotateVector(V(Reach,-10.*(1.-Inspect),-17.36+Bob+Inspect*3.));
        const FQuat Turn=Rotation.Quaternion()*FRotator(-7.,0.,0).Quaternion()*FRotator(0,-74.+5.*FMath::Sin(W.Time*.58)+Inspect*41.,0).Quaternion();
        const double Scale=.0317;
        const FTransform Small(Turn,Pivot-Turn.RotateVector(V(0,310.*Scale,0)),V(Scale));
        ViewCarry=Small;
        FTransform Payload;
        Payload.Blend(Last,Small,Ease);
        Payload.AddToTranslation(Z*(FMath::Sin(PI*Ease)*102.));
        House->SetActorTransform(Payload,false,nullptr,ETeleportType::TeleportPhysics);
        Gloves->SetActorLocationAndRotation(Pivot-Z*FMath::Square(1.-Ease)*82.,Rotation);
        Gloves->SetActorScale3D(V(.797));
        Layers(Gloves,T>.59&&!W.Wide);
        Target=-1;
        for(int i=0;i<3;i++){
            const V Gap=P-Plot(i);
            if(FMath::Abs(Gap.X)<249&&Gap.Y<-47&&Gap.Y>-344&&P.Z<123)Target=i;
        }
        Layers(Parcel,Target>=0&&T>=1.);
        if(Target>=0)Parcel->SetActorLocation(Plot(Target));
        if(T<1.){Label(W,TEXT("Hold the base level. The work lamp is still lit."),None);return;}
        if(Target>=0)Label(W,FString::Printf(TEXT("E   Set Qassurek down at %s"),Address(Target)),PutDown);
        else if(P.X>1190&&P.X<2095)Label(W,TEXT("Public footbridge   /   Keep the path clear   /   Carry on across"),PutDown);
        else Label(W,P.X>2035?TEXT("Face the blue roofs. Stand before either gilt parcel."):
            TEXT("Cross the footbridge to the two gardens on your right"),PutDown);
        return;
    }
    if(InTransit)return;
    for(int i=0;i<2;i++){
        const V Door=V(i?-22.:0.,i?620.:0.,87.);
        const bool Approaching=V::DistSquared(Door,Q)<147.*147.;
        const double Want=Approaching?(i?98.:-98.):0.;
        const double Next=FMath::FInterpConstantTo(Open[i],Want,double(Delta),198.);
        if(!FMath::IsNearlyEqual(Open[i],Next)){
            Open[i]=Next;
            Doors[i]->SetActorRelativeRotation(FRotator(0,Open[i],0));
        }
    }
    if(W.Wide||W.Inspect)return;
    const bool Grant=(Page.Listening&4)!=0;
    const bool BeenBack=(Page.Listening&8)!=0;
    const bool Accepted=Page.Order!=0;
    const bool Lane=Q.Y< -56&&Q.Y> -526&&FMath::Abs(Q.X)<264&&P.Z<143;
    const bool Viewed=V::DotProduct(Rotation.Vector(),(Plot(SiteId)+Z*143-Eye).GetSafeNormal())>.43;
    const double Bench=V::Dist(P,Plot(SiteId)+V(-56,246,365));
    const bool Desk=Indoor&&Q.Z<170&&V::Dist2D(Q,V(-154,187,0))<154;
    if(Indoor&&Q.Z>302&&Bench<178){
        if(!Accepted&&(!(Page.Listening&2)||(Page.Moves&&!BeenBack))){
            Label(W,Page.Moves?TEXT("E   Check the same faceplate for damp"):TEXT("E   Inspect the ivory moth on Yssavet's bench"),InspectBench);
        }else if(!Grant)Label(W,TEXT("E   Ask Yssavet for permission to move her Maskhouse"),Permission);
        else if(W.Village->Near!=27)Label(W,Accepted?TEXT("The apprentice's bench is free"):
            BeenBack?TEXT("The fitter is waiting at the downstairs counter"):TEXT("Step outside the front door and face the sign"),AtDoor);
    }else if(Desk&&!(Page.Order>0)){
        if(BeenBack)Label(W,TEXT("E   Fit the moth mask   /   9 coin to Yssavet"),Complete);
        else if(!Grant)Label(W,TEXT("E   Ask about the unfinished fitting"),Offer);
        else Label(W,Page.Moves?TEXT("Use the stairs to check the mask upstairs"):TEXT("The grant is yours. Step outside to lift the shop."),AtDoor);
    }else if(Lane&&Viewed&&W.Village->Near<0){
        if(Grant)Label(W,Page.Moves?TEXT("E   Lift the shop       F   Change the finish"):
            TEXT("E   Lift Qassurek with Yssavet aboard"),Collect);
        else Label(W,TEXT("E   Qassurek Maskhouse   /   Yssavet is upstairs"),Offer);
    }else if(Indoor&&Q.Z<302&&W.Village->Near<0){
        Label(W,BeenBack&&!Accepted?TEXT("The faceplate is dry. Bring it to the red counter."):
            Accepted?TEXT("Qassurek   /   One fitting delivered"):TEXT("Follow the red stair runner to Yssavet's workbench"),AtDoor);
    }else if(Grant&&W.Village->Near<0&&!Page.Moves&&V::Dist2D(Q,V::ZeroVector)<630.){
        Label(W,TEXT("Stand outside and look up at the Maskhouse sign"),AtDoor);
    }else if(SiteId!=0&&Occupied(P,0,16)){
        Label(W,FString::Printf(TEXT("Qassurek has moved to %s"),Address(SiteId)),HomeSign);
    }
    if(Page.Moves&&SiteId!=0&&Q.Y<0.&&Q.Y>-354&&FMath::Abs(Q.X)<269&&Viewed&&W.Village->Near<0&&Grant){
        Label(W,Style?TEXT("F   Restore the winter finish       E   Lift again"):
            TEXT("F   Try the watercolor finish       E   Lift again"),Treatment);
    }
}
bool FMaskhouse::Use(AWinterWalk& W,int Choice){
    if(!House||W.Inspect)return false;
    auto& Page=*W.Notebook;
    if(Choice==6&&(Active==Treatment||Active==Collect)&&Page.Moves>0&&!InTransit){
        Page.Finish=1-Style;
        Refinish(Page.Finish);
        W.PlayCue(TEXT("ShadowSwell"),.58f,1.41f);
        W.Line(Style?TEXT("Fresh ink on the walls. The windows still look out from the same room."):
            TEXT("Snow settles on the eaves. The fitting stays in Yssavet’s book."),3.6f);
        W.WriteBook();
        return true;
    }
    if(Choice)return Carrying;
    auto Voice=[&](const TCHAR* Words){
        if(Resident)Resident->TalkUntil=W.Time+4.15;
        W.Line(FString(TEXT("Yssavet    “"))+Words+TEXT("”"),5.3f);
    };
    switch(Active){
    case Offer:
        Page.Listening|=1;
        W.Line(TEXT("My mask curls in this damp. Come upstairs. I’ll show you where the moth landed."),5.f);
        break;
    case InspectBench:
        Page.Listening|=3;
        if(Page.Moves){
            Page.Listening|=8;
            Voice(TEXT("Same little crack below the wing. She’s dry. We can fit her downstairs."));
        }else Voice(TEXT("Before I painted the moth, it was a real one. Can you carry my whole shop over the water?"));
        W.PlayCue(TEXT("HandPress"),.31f,1.4f);
        break;
    case Permission:
        if(!(Page.Listening&2))return false;
        Page.Listening|=4;
        Voice(TEXT("My shop stays mine. You may carry us. Go outside and look back at the sign."));
        break;
    case Treatment:
    case Collect:
        if(!(Page.Listening&4)||InTransit)return true;
        Last=House->GetActorTransform();
        Carrying=InTransit=true;
        Picked=W.Time;
        Target=-1;
        Fold(true);
        W.PlayCue(TEXT("ShadowSwell"),.69f,.81f);
        W.Until=0;
        break;
    case PutDown:
        if(!Carrying||W.Time-Picked<1.)return true;
        if(Target<0){
            W.Line(TEXT("That would block the public path. The shop is safe in your hands."),2.4f);
            W.PlayCue(TEXT("HandPress"),.17f,.6f);
            return true;
        }
        if(Target!=SiteId){
            Page.Moves++;
            Page.Listening&=~8;
        }
        Page.Address=Target;
        Seat(Target);
        W.PlayCue(TEXT("HandPress"),.74f,.71f);
        W.Line(Page.Order?TEXT("Same address book. The fitting is still paid."):
            TEXT("The lamp never went out. Find Yssavet upstairs and check the moth."),4.6f);
        break;
    case Complete:
        if(Page.Order||!(Page.Listening&8)||Carrying)return true;
        Page.Order=1;
        Recall(W);
        Voice(TEXT("Nine coins, exactly. Keep the end of the thread. If it tugs, come and find me."));
        W.PlayCue(TEXT("HandPress"),.73f,1.17f);
        break;
    default:return Carrying;
    }
    W.WriteBook();
    return true;
}
