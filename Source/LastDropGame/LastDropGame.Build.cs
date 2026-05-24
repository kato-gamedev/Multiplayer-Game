// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class LastDropGame : ModuleRules
{
		
	public LastDropGame(ReadOnlyTargetRules Target) : base(Target)
	{
		// Turn of Unity
		bUseUnity = false;
		
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(
			new string[] {
				"LastDropGame"
			}
		);

        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });

        PublicDependencyModuleNames.AddRange(new string[] { 
			"EnhancedInput",
			"AnimGraphRuntime",
            "NavigationSystem",
			"UMG",
            "GameplayAbilities",
            "GameplayTags",
            "GameplayTasks",
            "OnlineSubsystemSteam",
            "OnlineSubsystemUtils",
            "KaosGASUtilities"
        });


        PrivateDependencyModuleNames.AddRange(new string[]
        {
	        "AdvancedSessions",
	        "OnlineSubsystemNull",
	        "CommonUI",
	        "Niagara", 
	        "GameFeatures", 
	        "ModularGameplay"
        });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}