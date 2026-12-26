using UnrealBuildTool;
using System.Collections.Generic;

public class TornadoEditorTarget : TargetRules
{
    public TornadoEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        ExtraModuleNames.Add("Tornado");
    }
}
