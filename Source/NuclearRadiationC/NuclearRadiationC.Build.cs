// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class NuclearRadiationC : ModuleRules
{
	public NuclearRadiationC(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "DeveloperSettings", "RHI" });

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
