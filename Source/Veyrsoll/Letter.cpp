#include "Winter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

void AWinterLetter::DrawHUD(){
    Super::DrawHUD();
    auto* Walk=GetWorld()->GetAuthGameMode<AWinterWalk>();
    if(!Canvas||!Walk||!Walk->Notebook)return;
    const float W=Canvas->SizeX,H=Canvas->SizeY;
    const float S=FMath::Min(W/1280.f,H/720.f),Mid=W*.5f;
    const FLinearColor Gold(1,.672f,.269f),Pearl(1,.922f,.79f),Ink(.005f,.013f,.025f,.91f);
    auto* Font=GEngine->GetLargeFont();
    auto Type=[&](FString Words,float x,float y,float Size,FLinearColor Color,bool Centred=true){
        float w=0,h=0;
        GetTextSize(Words,w,h,Font,Size*S);
        float l=x-(Centred?w*.5f:0.f);
        DrawText(Words,FLinearColor(0,0,0,.86f),l+S,y+1.8f*S,Font,Size*S);
        DrawText(Words,Color,l,y,Font,Size*S);
    };
    auto Bar=[&](float y,float Size,FLinearColor Arg){DrawRect(Arg,Mid-Size*S*.5f,y,Size*S,1.2f*S);};
    if(Walk->Wide){
        Type(TEXT("D H O R V E S S     W A L K"),Mid,H-109*S,1.42f,Pearl);
        Bar(H-72*S,217,Gold);
        Type(TEXT("TAB   /   Return to your footsteps"),Mid,H-59*S,.83f,Gold);
        return;
    }
    if(Walk->Inspect){
        DrawRect(Ink,Mid-351*S,H*.5f-145*S,702*S,292*S);
        Bar(H*.5f-144*S,702,Gold);
        Type(TEXT("T H E    T H I R T E E N T H    F A R E"),Mid,H*.5f-99*S,.93f,Gold);
        Type(TEXT("The conductor holds out a single seat."),Mid,H*.5f-47*S,1.23f,Pearl);
        Type(TEXT("1    Let your shadow take the train"),Mid,H*.5f+6*S,1.f,Gold);
        Type(TEXT("2    Tear both tickets and look beneath the display"),Mid,H*.5f+42*S,1.f,Gold);
        Type(TEXT("Esc    Step away"),Mid,H*.5f+102*S,.78f,Pearl);
        return;
    }
    DrawRect(Ink,28*S,26*S,245*S,64*S);
    DrawRect(Gold,28*S,26*S,2*S,64*S);
    Type(TEXT("D H O R V E S S   W A L K"),43*S,36*S,.79f,Gold,false);
    const int32 Marks=Walk->Notebook->Marks;
    Type((Marks&4)?TEXT("Two passengers"):(Marks&2)?TEXT("A shadow on loan"):(Marks&1)?TEXT("The public crossing"):TEXT("The night train"),43*S,56*S,.98f,Pearl,false);
    if(Walk->Time<14)Type(TEXT("WASD   Walk    /    Shift   Run    /    Right click   Focus    /    Tab   Table view"),Mid,H-39*S,.78f,Pearl);
    else Type(TEXT("TAB   /   Table view"),W-108*S,39*S,.81f,Pearl);
    if(!Walk->Replay.IsEmpty()){
        const float Left=FMath::Clamp((Walk->Time-Walk->ReplayAt)/(2.65f+.05f*Walk->Replay.Num()),0.f,1.f);
        Bar(H-128*S,271*(1-Left),FLinearColor(.21f,.88f,1));
    }
    const bool Talking=Walk->Time<Walk->Until;
    const FString Words=Talking?Walk->Caption:Walk->Hint;
    float TextWidth=0,TextHeight=0;
    GetTextSize(Words,TextWidth,TextHeight,Font,S);
    DrawRect(Ink,Mid-TextWidth*.5f-19*S,H-101*S,TextWidth+38*S,TextHeight+20*S);
    Type(Words,Mid,H-91*S,1,Talking?Pearl:Gold);
    DrawRect(FLinearColor(1,.9f,.71f,.88f),Mid-1.25*S,H*.5f-1.25*S,S*2.5f,S*2.5f);
}
