using UnrealBuildTool;

public class BulletSystemEditor : ModuleRules
{
	public BulletSystemEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.AddRange(new[]
		{
			"Core",
			"CoreUObject",
			"BulletSystem",
			"PropertyEditor",
			"StructUtilsEditor",
			"SlateCore"
		});
	}
}
