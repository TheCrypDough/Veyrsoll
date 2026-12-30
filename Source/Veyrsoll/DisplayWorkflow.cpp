#include "Winter.h"
#include "Engine/Texture2D.h"
#include "Sound/SoundWave.h"
#if WITH_EDITOR
#include "EditorFramework/AssetImportData.h"
#endif

bool UDisplayWorkflow::PrepareTexture(UTexture2D* Texture){
#if WITH_EDITOR
    if(!Texture||!Texture->GetPathName().StartsWith(TEXT("/Game/Display/")))return false;
    // A baked, redistributable asset must not retain Interchange's absolute
    // factory node IDs. The editable source is Art/<texture name>.png.
    Texture->Modify();
    Texture->AssetImportData=NewObject<UAssetImportData>(Texture);
    Texture->MarkPackageDirty();
    return true;
#else
    return false;
#endif
}
bool UDisplayWorkflow::PrepareRecording(USoundWave* Recording){
#if WITH_EDITOR
    if(!Recording||!Recording->GetPathName().StartsWith(TEXT("/Game/Listening/")))return false;
    Recording->Modify();
    Recording->AssetImportData=NewObject<UAssetImportData>(Recording);
    Recording->MarkPackageDirty();
    return true;
#else
    return false;
#endif
}
