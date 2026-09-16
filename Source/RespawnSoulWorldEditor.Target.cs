// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class RespawnSoulWorldEditorTarget : TargetRules
{
    [System.Obsolete]
    public RespawnSoulWorldEditorTarget( TargetInfo Target) : base(Target)
	{
        Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("RespawnSoulWorld");
	}
}
