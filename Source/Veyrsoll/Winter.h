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
    UPROPERTY() TObjectPtr<AActor> Eye;
    UPROPERTY() TObjectPtr<class UWinterMemory> Notebook;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Glow;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Surface;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Lantern;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Detail;
    UPROPERTY() TObjectPtr<class UMaterialInterface> Sky;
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
};

UCLASS()
class AWinterLetter : public AHUD {
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};

UCLASS()
class UWinterMemory : public USaveGame {
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame) int32 Marks=0;
    UPROPERTY(SaveGame) int32 Ending=0;
};
