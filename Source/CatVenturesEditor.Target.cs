using UnrealBuildTool;

public class CatVenturesEditorTarget : TargetRules
{
    public CatVenturesEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V7;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
        ExtraModuleNames.Add("CatVentures");
    }
}
