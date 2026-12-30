#include "Winter.h"
#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundWave.h"

void AWinterWalk::StartSound(){
    for(const TCHAR* Id:{TEXT("Boot0"),TEXT("Boot1"),TEXT("Boot2"),TEXT("Boot3"),TEXT("Departure"),
            TEXT("WinterScore"),TEXT("WorkshopAir"),TEXT("HandPress"),TEXT("ShadowSwell")}){
        auto Path=FString::Printf(TEXT("/Game/Listening/%s.%s"),Id,Id);
        auto* Wave=LoadObject<USoundWave>(nullptr,*Path);
        if(Wave)Cues.Add(FName(Id),Wave);
        else UE_LOG(LogTemp,Error,TEXT("VEYS_AUDIO_MISSING %s"),Id);
    }
    UE_LOG(LogTemp,Display,TEXT("VEYS_AUDIO cues=%d"),Cues.Num());
    NextMusic=1.8f;
}
void AWinterWalk::PlayCue(FName Id,float Volume,float Pitch){
    if(bMuted)return;
    if(auto* Sound=Cues.Find(Id)) UGameplayStatics::PlaySound2D(this,Sound->Get(),Volume,Pitch);
}
void AWinterWalk::ToggleSound(){
    bMuted=!bMuted;
    if(IsValid(Wind))Wind->SetPaused(bMuted);
    if(IsValid(Music))Music->SetPaused(bMuted);
    Line(bMuted?TEXT("Sound off"):TEXT("Sound on"),1.4f);
}
void AWinterWalk::SoundTick(float Seconds){
    if(bMuted||!GetWorld()->AllowAudioPlayback())return;
    if(!IsValid(Wind)){
        if(auto* Cue=Cues.Find(TEXT("WorkshopAir")))Wind=UGameplayStatics::SpawnSound2D(this,Cue->Get(),.63f);
    }
    if(Time>=NextMusic&&(!IsValid(Music)||!Music->IsPlaying())){
        if(auto* Cue=Cues.Find(TEXT("WinterScore"))){
            Music=UGameplayStatics::SpawnSound2D(this,Cue->Get(),.58f);
            NextMusic=Time+Cue->Get()->Duration+36.f;
        }
    }
    auto* Walker=Cast<AWinterGuest>(UGameplayStatics::GetPlayerPawn(this,0));
    if(!Walker||Wide)return;
    const FVector Here=Walker->GetActorLocation();
    const bool OnFoot=Walker->GetCharacterMovement()->IsMovingOnGround();
    const float Speed=Walker->GetVelocity().Size2D();
    if(!OnFoot||Speed<22){FootDistance=0;return;}
    const bool IsBridge=Here.X>1312&&Here.X<2000;
    FootDistance+=Seconds*Speed;
    const float StepLength=FMath::Clamp(62.f+.141f*Speed,74.f,151.f);
    if(FootDistance>StepLength){
        FootDistance=FMath::Fmod(FootDistance,StepLength);
        static const int Feet[]={0,1,2,3,1,3,2,0,3,2,1,0};
        const int n=Feet[FootIndex++%UE_ARRAY_COUNT(Feet)];
        const float Weight=FMath::Clamp(Speed/520.f,.31f,.82f);
        PlayCue(*FString::Printf(TEXT("Boot%d"),n),Weight,(IsBridge?.78f:.96f)+.031f*n);
    }
}
