// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class LastDropTarget : TargetRules
{
	public LastDropTarget( TargetInfo Target) : base(Target)
	{ 
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("LastDropGame");
        
		// Comment if using launcher engine build
		// BuildEnvironment = TargetBuildEnvironment.Unique;
		bOverrideBuildEnvironment = true;
		bUseLoggingInShipping = true;
	}
}
