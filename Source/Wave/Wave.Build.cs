// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Wave : ModuleRules
{
	public Wave(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
            "GameplayTags" ,
            "GameplayTasks",
            "AnimGraphRuntime",
            "MotionWarping",
            "Niagara",
            "NavigationSystem",
            "MoviePlayer",
            "ModularGameplay"
        });

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Wave",
			"Wave/Variant_Platforming",
			"Wave/Variant_Platforming/Animation",
			"Wave/Variant_Combat",
			"Wave/Variant_Combat/AI",
			"Wave/Variant_Combat/Animation",
			"Wave/Variant_Combat/Gameplay",
			"Wave/Variant_Combat/Interfaces",
			"Wave/Variant_Combat/UI",
			"Wave/Variant_SideScrolling",
			"Wave/Variant_SideScrolling/AI",
			"Wave/Variant_SideScrolling/Gameplay",
			"Wave/Variant_SideScrolling/Interfaces",
			"Wave/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
