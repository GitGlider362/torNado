using UnrealBuildTool;
using System.Collections.Generic;

public class TornadoTarget : TargetRules
{
    public TornadoTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        ExtraModuleNames.Add("Tornado");
    }
}
