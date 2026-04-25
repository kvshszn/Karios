using UnrealBuildTool;
using System.Collections.Generic;

public class KariosTarget : TargetRules
{
	public KariosTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Karios");
	}
}
