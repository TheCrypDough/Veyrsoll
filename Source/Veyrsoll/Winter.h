#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/SaveGame.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Winter.generated.h"

UCLASS()
class UDisplayWorkflow : public UBlueprintFunctionLibrary {
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable,Category="Veyrsoll|Art")
    static bool PrepareTexture(class UTexture2D* Texture);
    UFUNCTION(BlueprintCallable,Category="Veyrsoll|Art")
    static bool PrepareRecording(class USoundWave* Recording);
};

UCLASS()
class AWinterWalk : public AGameModeBase {
    GENERATED_BODY()
public:
    AWinterWalk();
    virtual void BeginPlay() override;
    virtual void Tick(float Seconds) override;
    void Interact(int Choice=0);
    void SetView(bool Overview);
    UPROPERTY() TObjectPtr<AActor> Display;
    UPROPERTY() TObjectPtr<AActor> Lookout;
    UPROPERTY() TObjectPtr<AActor> Train;
    UPROPERTY() TObjectPtr<AActor> Light;
    UPROPERTY() TObjectPtr<AActor> Snow;
    UPROPERTY() TObjectPtr<AActor> Portal;
    UPROPERTY() TObjectPtr<AActor> MinuteHand;
    float HandTurn=0;
    float DialTime=-100;
    bool bPauseMenu=false;
    float Sensitivity=1.f;
    bool bInvertLook=false;
    bool bHeadMotion=true;
    void RestartJourney();
    UPROPERTY() TObjectPtr<AActor> Eye;
    UPROPERTY() TObjectPtr<class UWinterMemory> Notebook;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Glow;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Surface;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Lantern;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Detail;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Sky;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Spruce;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Metal;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Drift;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Road;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Principals;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Sitters;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Neighbours;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Locks;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Weave;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Pigments;
    UPROPERTY() TObjectPtr<class UMaterialInterface> China;
    TSharedPtr<struct FVillage> Village;
    bool bFitting=false, bCarryTest=false;
    FString Hint, Caption;
    float Time=0, Until=0, Started=-1;
    int Focus=-1, Shot=0;
    bool Wide=false, Inspect=false, Testing=false, Restoring=false;
    UPROPERTY() TObjectPtr<AActor> Twin;
    UPROPERTY() TArray<TObjectPtr<AActor>> Seals;
    TArray<FVector> Trail, Replay;
    float SampleAt=0, ReplayAt=0, Ready=0, LastTrail=0, Cooling=0;
    bool bPaired=false;
    void Split();
    void Echo(float Seconds);
    void Line(const FString& Words,float Duration=4.f);
    void BuildStreet();
    void Refresh();
    void WriteBook();
    void CheckWalk();
    void CheckInput();
    void CheckFitting();
    void CheckCarry();
    bool bCheckingInput=false;
    void StartSound();
    void PlayCue(FName Id, float Volume=1.f, float Pitch=1.f);
    void SoundTick(float Seconds);
    UPROPERTY() TMap<FName,TObjectPtr<class USoundWave>> Cues;
    UPROPERTY() TObjectPtr<class UAudioComponent> Music;
    UPROPERTY() TObjectPtr<class UAudioComponent> Wind;
    float NextMusic=0.f, FootDistance=0.f;
    int FootIndex=0;
    bool bMuted=false, bGuide=true;
    void ToggleSound();
};

UCLASS()
class AWinterGuest : public ACharacter {
    GENERATED_BODY()
public:
    AWinterGuest();
    virtual void Tick(float Seconds) override;
    virtual void BeginPlay() override;
    UPROPERTY() TObjectPtr<class UCameraComponent> Lens;
    float Steps=0, Pace=0, Stride=0;
    bool bInputStarted=false;
};

UCLASS()
class AWinterLetter : public AHUD {
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
    UPROPERTY(Transient) TObjectPtr<class UFont> Book;
    UPROPERTY(Transient) TObjectPtr<class UFont> Label;
};

UCLASS()
class UWinterMemory : public USaveGame {
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) int32 Marks=0;
    UPROPERTY(SaveGame) int32 Ending=0;
    // Private observations and the offline copy of the occupied building.
    // Connected sessions resolve the shop from the realm, never a guest save.
    UPROPERTY(SaveGame) int32 Listening=0;
    UPROPERTY(SaveGame) int32 Address=0;
    UPROPERTY(SaveGame) int32 Order=0;
    UPROPERTY(SaveGame) int32 Finish=0;
    UPROPERTY(SaveGame) int32 Moves=0;
    UPROPERTY(SaveGame) int32 Promises=0;
    UPROPERTY(SaveGame) int32 Coins=0;
    UPROPERTY(SaveGame) TMap<int32,int32> Meetings;
    UPROPERTY(SaveGame) TMap<int32,FString> LastWords;
    UPROPERTY(SaveGame) int32 Beyond=0;
    UPROPERTY(SaveGame) int32 Kin=0;
    UPROPERTY(SaveGame) int32 Companion=0;
    UPROPERTY(SaveGame) int32 GuestRole=0;
};

// Lightweight level anchor. Its preview is transient and never cooked into a map.
UCLASS()
class ADhorvessPreview : public AActor {
    GENERATED_BODY()
public:
    ADhorvessPreview();
#if WITH_EDITOR
    virtual void PostRegisterAllComponents() override;
    bool PreviewReady(float Seconds);
    void SchedulePreview();
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    virtual void Destroyed() override;
    void ClearPreview();
    TArray<TWeakObjectPtr<AActor>> Generated;
    bool bBuilt=false, bPositioned=false, bScheduled=false;
#endif
};
