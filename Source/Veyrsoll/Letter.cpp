#include "Winter.h"
#include "Maskhouse.h"
#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "Engine/Font.h"
#include "Engine/World.h"
#include "Fonts/CompositeFont.h"
#include "Fonts/FontMeasure.h"
#include "Fonts/SlateFontInfo.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/Paths.h"
#include "Rendering/SlateRenderer.h"

void AWinterLetter::DrawHUD(){
    Super::DrawHUD();
    auto* Walk=GetWorld()->GetAuthGameMode<AWinterWalk>();
    if(!Canvas||!Walk||!Walk->Notebook||!FSlateApplication::IsInitialized())return;
    if(!Walk->bGuide&&!Walk->Inspect&&!Walk->bPauseMenu)return;
    if(!Book||!Label){
        // Canvas requires a UFont even when Slate can measure a raw typeface.
        auto Face=[this](const TCHAR* File){
            auto* NewFace=NewObject<UFont>(this);
            NewFace->FontCacheType=EFontCacheType::Runtime;
            NewFace->GetMutableInternalCompositeFont()=FCompositeFont(NAME_None,
                FPaths::ProjectDir()/TEXT("Resources/Lettering")/File,EFontHinting::Auto,EFontLoadingPolicy::LazyLoad);
            return NewFace;
        };
        Label=Face(TEXT("Inter-SemiBold.ttf"));
        Book=Face(TEXT("EBGaramond-Medium.ttf"));
    }
    const float W=Canvas->SizeX,H=Canvas->SizeY,Mid=W*.5f;
    const float Scale=FMath::Min(W/1376.f,H/774.f);
    const FLinearColor Gold(1,.694f,.313f),Pearl(1,.946f,.844f),Dark(.006f,.012f,.021f,.94f),Shadow(0,0,0,.94f);
    const FLinearColor Muted(.8f,.783f,.709f);
    const auto Measure=FSlateApplication::Get().GetRenderer()->GetFontMeasureService();
    auto Font=[&](bool Roman,float Points){
        return FSlateFontInfo(Roman?Book.Get():Label.Get(),FMath::Max(8.f,float(FMath::RoundToInt(Points*Scale))));
    };
    auto Type=[&](FString Words,float x,float y,float Size,FLinearColor Colour,bool Roman=false,int Align=0,float Limit=0.f){
        FSlateFontInfo Style=Font(Roman,Size);
        FVector2D Extent=Measure->Measure(Words,Style);
        if(Limit>0&&Extent.X>Limit){
            Style=Font(Roman,float(Size*Limit/Extent.X));
            Extent=Measure->Measure(Words,Style);
        }
        FCanvasTextItem Letters(FVector2D(FMath::RoundToDouble(x-Extent.X*(.5-.5*Align)),
            FMath::RoundToDouble(y-Extent.Y*.5)),FText::FromString(Words),Style,Colour);
        Letters.EnableShadow(Shadow,FVector2D(1,FMath::Max(1.f,Scale*1.6f)));
        Canvas->DrawItem(Letters);
    };
    auto Rule=[&](float x,float y,float width,FLinearColor Colour){
        DrawRect(Colour,x-width*Scale*.5f,y,width*Scale,FMath::Max(Scale,1.f));
    };
    auto Gem=[&](float x,float y,float radius,FLinearColor Colour){
        const float r=radius*Scale;
        for(int s:{-1,1}){
            DrawLine(x-s*r,y,x,y+r,Colour,Scale*1.27f);
            DrawLine(x-s*r,y,x,y-r,Colour,Scale*1.27f);
        }
    };
    auto Shade=[&](float y,float Size,float Alpha,bool EdgeTop){
        for(int j=0;j<83;j++){
            const float d=j/82.f;
            const float a=Alpha*(1-d)*(1-d);
            const float y0=FMath::FloorToFloat(y+(EdgeTop?j:-j-1)*Size/83.f);
            const float y1=FMath::FloorToFloat(y+(EdgeTop?j+1:-j)*Size/83.f);
            if(y1>y0)DrawRect(FLinearColor(.002f,.007f,.014f,a),0,y0,W,y1-y0);
        }
    };
    if(Walk->bPauseMenu){
        const float C=H*.5f;
        DrawRect(FLinearColor(.002f,.004f,.009f,.56f),0,0,W,H);
        DrawRect(Dark,Mid-315*Scale,C-278*Scale,630*Scale,556*Scale);
        for(int s:{-1,1}){
            Rule(Mid,C+266*Scale*s,602,Gold);
            Gem(Mid+265*Scale*s,C-214*Scale,6,Gold);
        }
        Type(TEXT("Veyrsoll"),Mid,C-211*Scale,31,Pearl,true);
        Type(TEXT("WASD  Walk     Shift  Run     E  Use     R  Shadow     Tab  Table"),Mid,C-149*Scale,11,Muted);
        auto Row=[&](int i,FString Key,FString What){
            const float y=C+(-94+41*i)*Scale;
            Type(Key,Mid-240*Scale,y,11,Gold,false,1);
            Type(What,Mid+238*Scale,y,16,Pearl,true,-1);
        };
        Row(0,TEXT("Left / Right"),FString::Printf(TEXT("Mouse speed   %.0f%%"),Walk->Sensitivity*100));
        Row(1,TEXT("I"),Walk->bInvertLook?TEXT("Vertical look   Inverted"):TEXT("Vertical look   Normal"));
        Row(2,TEXT("B"),Walk->bHeadMotion?TEXT("Head movement   On"):TEXT("Head movement   Off"));
        Row(3,TEXT("M"),Walk->bMuted?TEXT("Sound   Off"):TEXT("Sound   On"));
        Row(4,TEXT("H"),Walk->bGuide?TEXT("Guidance   Visible"):TEXT("Guidance   Hidden"));
        Row(5,TEXT("N"),TEXT("Replay without changing my save"));
        Row(6,TEXT("Q"),TEXT("Leave Dhorvess"));
        Rule(Mid,C+187*Scale,481,FLinearColor(.54f,.36f,.163f,.64f));
        Type(TEXT("P    Return to the street"),Mid,C+225*Scale,12,Gold);
        return;
    }
    if(Walk->Inspect){
        Shade(H,H,.83f,false);
        const float Centre=H*.53f;
        DrawRect(Dark,Mid-346*Scale,Centre-187*Scale,692*Scale,374*Scale);
        for(int s:{-1,1}){
            Rule(Mid,Centre+177*Scale*s,670,FLinearColor(.71f,.431f,.17f,.65f));
            Gem(Mid+308*Scale*s,Centre-136*Scale,5,Gold);
        }
        Type(TEXT("D H O R V E S S      /      1 3"),Mid,Centre-132*Scale,11,Gold);
        Type(TEXT("The carriage has one empty seat."),Mid,Centre-72*Scale,27,Pearl,true);
        Type(TEXT("You can hear someone knocking under the floor."),Mid,Centre-34*Scale,14,Muted,true);
        for(int i=0;i<2;i++){
            const float y=Centre+(21+48*i)*Scale;
            Gem(Mid-244*Scale,y,17,Gold);
            Type(i?TEXT("2"):TEXT("1"),Mid-244*Scale,y,11,Pearl);
            Type(i?TEXT("Tear the tickets. Follow the knocking."):TEXT("Let my shadow take the train."),Mid-212*Scale,y,19,Pearl,true,1);
        }
        Type(TEXT("Esc    Step away"),Mid,Centre+139*Scale,11,Muted);
        return;
    }
    if(Walk->Wide){
        Shade(H,245*Scale,.94f,false);
        Type(TEXT("Dhorvess Walk"),Mid,H-105*Scale,28,Pearl,true);
        for(int s:{-1,1})Rule(Mid+76*Scale*s,H-73*Scale,123,Gold);
        Gem(Mid,H-73*Scale,5,Gold);
        Type(TEXT("TAB    Return to your footsteps"),Mid,H-44*Scale,11,Gold);
        return;
    }
    Shade(0,147*Scale,.74f,true);
    Shade(H,188*Scale,.82f,false);
    const int32 Marks=Walk->Notebook->Marks;
    const TCHAR* Track=(Marks&4)?TEXT("Two passengers"):(Marks&2)?TEXT("A shadow on loan"):
        (Marks&1)?TEXT("The public crossing"):TEXT("The night train");
    if(Walk->Notebook->Ending==1)Track=TEXT("The empty platform");
    if(Walk->Notebook->Ending==2)Track=TEXT("Below the boards");
    if(Walk->Village&&Walk->Village->House){
        const auto& Shop=*Walk->Village->House;
        if(Shop.Carrying)Track=TEXT("A house in your hands");
        else if(Shop.Active!=FMaskhouse::None||(!Marks&&!Walk->Notebook->Order))
            Track=Walk->Notebook->Order?TEXT("A fitting delivered"):TEXT("The moth in the window");
    }
    Type(TEXT("D H O R V E S S   W A L K"),39*Scale,37*Scale,10,Gold,false,1);
    Type(Track,37*Scale,72*Scale,22,Pearl,true,1);
    Type(TEXT("TAB    Table view        H    Hide        P    Options"),W-38*Scale,40*Scale,10,Muted,false,-1);
    if(Walk->Time<13){
        Type(TEXT("WASD    Walk         Shift    Run         Space    Jump         Right mouse    Look closer"),Mid,H-29*Scale,10,Pearl);
    }
    if(!Walk->Replay.IsEmpty()){
        const float Left=FMath::Clamp((Walk->Time-Walk->ReplayAt)/(2.65f+.05f*Walk->Replay.Num()),0.f,1.f);
        Rule(Mid,H-131*Scale,231*Left,FLinearColor(.319f,.842f,1));
    }
    const bool Talking=Walk->Time<Walk->Until;
    const FString Words=Talking?Walk->Caption:Walk->Hint;
    const float Y=H-(Walk->Time<13?81.f:63.f)*Scale;
    const float Width=FMath::Min(W*.89f, float(Measure->Measure(Words,Font(true,18)).X)+62*Scale);
    for(int s:{-1,1})Gem(Mid+(Width*.5f)*s,Y,4,Gold);
    Type(Words,Mid,Y,18,Talking?Pearl:Gold,true,0,Width-30*Scale);
    Gem(Mid,H*.5f,2.3f,FLinearColor(1,.88f,.66f,.72f));
}
