#include "Bench.h"
#include "Components/SceneComponent.h"
#if WITH_EDITOR
#include "Editor.h"
#include "Containers/Ticker.h"
#include "EngineUtils.h"
#include "Engine/Level.h"
#include "UnrealEdGlobals.h"
#include "Editor/UnrealEdEngine.h"
#include "LevelEditorViewport.h"
#include "Misc/CommandLine.h"
#endif

ADhorvessPreview::ADhorvessPreview(){
    RootComponent=CreateDefaultSubobject<USceneComponent>(TEXT("TableOrigin"));
#if WITH_EDITORONLY_DATA
    bIsEditorOnlyActor=true;
#endif

}

#if WITH_EDITOR
void ADhorvessPreview::PostRegisterAllComponents(){
    Super::PostRegisterAllComponents();
    SchedulePreview();
}
void ADhorvessPreview::SchedulePreview(){
    if(!GetWorld() || GetWorld()->WorldType!=EWorldType::Editor || bBuilt || bScheduled || IsRunningCommandlet())return;
    bScheduled=true;
    FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this,&ADhorvessPreview::PreviewReady),.35f);
}
bool ADhorvessPreview::PreviewReady(float Seconds){
    UWorld* World=GetWorld();
    if(!World || World->WorldType!=EWorldType::Editor || bBuilt || IsActorBeingDestroyed())return false;
    if(!GEditor || GEditor->PlayWorld || World!=GEditor->GetEditorWorldContext().World())return true;
    FLevelEditorViewportClient* View=nullptr;
    for(auto* Candidate:GEditor->GetLevelViewportClients()){
        if(Candidate && Candidate->IsPerspective() && Candidate->GetWorld()==World){ View=Candidate; break; }
    }
    if(!View)return true;
    bScheduled=false;
    bBuilt=true;
    auto* LevelPackage=World->PersistentLevel->GetOutermost();
    const bool Dirty=LevelPackage->IsDirty();
    AWinterWalk* Preview=DisplayArt::Stamp<AWinterWalk>(World);
    if(!Preview)return false;
    Preview->BuildStreet();
    for(TActorIterator<AActor> I(World);I;++I){
        if(I->ActorHasTag(TEXT("DhorvessPreview")))Generated.Add(*I);
    }
    if(!Dirty)LevelPackage->SetDirtyFlag(false);
    FEditorDelegates::PreBeginPIE.AddWeakLambda(this,[this](bool){ClearPreview();});
    FEditorDelegates::EndPIE.AddWeakLambda(this,[this](bool){
        FEditorDelegates::EndPIE.RemoveAll(this);
        SchedulePreview();
    });
    if(!bPositioned){
        // Aim the first view down the street. Leave later, artist-chosen views alone.
        View->SetViewLocation(FVector(-277,4,162));
        View->SetViewRotation(FRotator(4.3,0,0));
        View->Invalidate();
        bPositioned=true;
    }
    UE_LOG(LogTemp,Display,TEXT("VEYS_EDITOR_READY pieces=%d"),Generated.Num());
    return false;
}
void ADhorvessPreview::ClearPreview(){
    FEditorDelegates::PreBeginPIE.RemoveAll(this);
    if(!bBuilt)return;
    bBuilt=false;
    for(auto& Ref:Generated){
        if(auto* A=Ref.Get();A&&A->GetWorld()==GetWorld()&&!A->IsActorBeingDestroyed())A->Destroy(false,false);
    }
    Generated.Reset();
}
void ADhorvessPreview::EndPlay(const EEndPlayReason::Type Reason){
    ClearPreview();
    Super::EndPlay(Reason);
}
void ADhorvessPreview::Destroyed(){
    ClearPreview();
    Super::Destroyed();
}
#endif
