using UnrealBuildTool;
public class Veyrsoll : ModuleRules
{
    public Veyrsoll(ReadOnlyTargetRules Target) : base(Target) {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "ProceduralMeshComponent" });
        PrivateDependencyModuleNames.AddRange(new[] { "Slate", "SlateCore", "AudioMixer", "Json", "JsonUtilities", "HTTP" });
        RuntimeDependencies.Add("$(ProjectDir)/Resources/Lettering/*.ttf", StagedFileType.NonUFS);
        RuntimeDependencies.Add("$(ProjectDir)/Resources/Lettering/*.txt", StagedFileType.NonUFS);
        RuntimeDependencies.Add("$(ProjectDir)/Resources/Cast/*.json", StagedFileType.NonUFS);
        RuntimeDependencies.Add("$(ProjectDir)/Resources/Cast/*.txt", StagedFileType.NonUFS);
        if (Target.bBuildEditor) PrivateDependencyModuleNames.Add("UnrealEd");
    }
}
