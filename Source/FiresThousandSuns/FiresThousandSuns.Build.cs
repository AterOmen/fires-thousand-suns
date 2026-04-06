using UnrealBuildTool;

public class FiresThousandSuns : ModuleRules
{
	public FiresThousandSuns(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bEnableExceptions = true;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"RHI",
			"InputCore",
			"HeadMountedDisplay",
			"NavigationSystem",
			"AIModule",
			"Niagara",
			"EnhancedInput",
			"Slate",
			"AudioWidgets",
			"SlateCore",
			"CommonUI",
			"ImageWrapper",
			"AssetRegistry",
			"ApplicationCore",
			"Coosys"
        });
		/*PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "Niagara"));*/
		//PublicIncludePaths.Add("Coosys/Public");
	}
}
