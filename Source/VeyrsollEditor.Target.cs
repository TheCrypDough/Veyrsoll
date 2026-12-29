using UnrealBuildTool;
public class VeyrsollEditorTarget : TargetRules
{
    public VeyrsollEditorTarget(TargetInfo Target) : base(Target) {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Veyrsoll");
    }
}
