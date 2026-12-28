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
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"MistLand_Client",
			"MistLand_Client/Core",
			"MistLand_Client/Inventory",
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
	}
}
