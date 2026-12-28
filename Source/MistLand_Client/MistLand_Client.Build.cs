// Copyright Epic Games, Inc. All Rights Reserved.
// Use of this file is governed by the Unreal Engine End User License Agreement in LICENSE.txt (https://www.unrealengine.com/eula), unless a custom license from Epic governs your use.

using UnrealBuildTool;

public class MistLand_Client : ModuleRules
{
	public MistLand_Client(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"MistLand_Client",
			"MistLand_Client/Variant_Platforming",
			"MistLand_Client/Variant_Platforming/Animation",
			"MistLand_Client/Variant_Combat",
			"MistLand_Client/Variant_Combat/AI",
			"MistLand_Client/Variant_Combat/Animation",
			"MistLand_Client/Variant_Combat/Gameplay",
			"MistLand_Client/Variant_Combat/Interfaces",
			"MistLand_Client/Variant_Combat/UI",
			"MistLand_Client/Variant_SideScrolling",
			"MistLand_Client/Variant_SideScrolling/AI",
			"MistLand_Client/Variant_SideScrolling/Gameplay",
			"MistLand_Client/Variant_SideScrolling/Interfaces",
			"MistLand_Client/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
