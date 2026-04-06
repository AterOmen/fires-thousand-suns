// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Coosys : ModuleRules
{
	public Coosys(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicIncludePaths.AddRange(
			new string[] {
				// ... add public include paths required here ...
			}
			);
				
		
		PrivateIncludePaths.AddRange(
			new string[] {
				// ... add other private include paths required here ...
			}
			);
			
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"ApplicationCore",
				"CommonUI",
				"UMG",
				"InputCore",
				"EnhancedInput"
				// ... add other public dependencies that you statically link with here ...
			}
			);
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"RHI",
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
				//"CommonUI"
				// ... add private dependencies that you statically link with here ...	
			}
			);
		
		
		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
				//"CommonUI"
				// ... add any modules that your module loads dynamically here ...
			}
			);
	}
}
