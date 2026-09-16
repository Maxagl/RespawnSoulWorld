// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class RespawnSoulWorld : ModuleRules
{
	public RespawnSoulWorld(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        // Project-wide compile-time switch for DrawDebug helpers.  Set this to
        // true to retain debug drawing in a Shipping build when explicitly needed.
        bool bEnableDrawDebug = Target.Configuration != UnrealTargetConfiguration.Shipping;
        PublicDefinitions.Add($"RSW_ENABLE_DRAW_DEBUG={(bEnableDrawDebug ? 1 : 0)}");
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
        "GameplayTags",
		"GameplayTasks",
        "UMG",
        "AnimGraphRuntime",
        "MotionWarping",
        "Niagara",
        "NavigationSystem",
        "MoviePlayer",
        "GameplayAbilities",
        "CommonInput",
        "CommonUI",
        "AIModule",
        "DeveloperSettings",
        "PropertyPath",
        "BulletSystem"
        });

		PrivateDependencyModuleNames.AddRange(new string[] {  });

        // Uncomment if you are using Slate UI
        PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
    }
}
