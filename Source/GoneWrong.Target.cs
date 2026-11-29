using UnrealBuildTool;
using System.Collections.Generic;

public class GoneWrongTarget : TargetRules
{
	public GoneWrongTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("GoneWrong");
	}
}
