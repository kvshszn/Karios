using UnrealBuildTool;
using System.Collections.Generic;

public class KariosEditorTarget : TargetRules
{
	public KariosEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Karios");
	}
}
