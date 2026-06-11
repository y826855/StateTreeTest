// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class GunnerMgr : ModuleRules
{
	public GunnerMgr(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"NavigationSystem",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"GameplayTags"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"GunnerMgr",
			"GunnerMgr/Variant_Platforming",
			"GunnerMgr/Variant_Platforming/Animation",
			"GunnerMgr/Variant_Combat",
			"GunnerMgr/Variant_Combat/AI",
			"GunnerMgr/Variant_Combat/Animation",
			"GunnerMgr/Variant_Combat/Gameplay",
			"GunnerMgr/Variant_Combat/Interfaces",
			"GunnerMgr/Variant_Combat/UI",
			"GunnerMgr/Variant_SideScrolling",
			"GunnerMgr/Variant_SideScrolling/AI",
			"GunnerMgr/Variant_SideScrolling/Gameplay",
			"GunnerMgr/Variant_SideScrolling/Interfaces",
			"GunnerMgr/Variant_SideScrolling/UI",
			"GunnerMgr/Tactical",
			"GunnerMgr/Tactical/AIKnowledge",
			"GunnerMgr/Tactical/Character",
			"GunnerMgr/Tactical/Controller",
			"GunnerMgr/Tactical/Debug",
			"GunnerMgr/Tactical/EQS",
			"GunnerMgr/Tactical/StateTree",
			"GunnerMgr/Tactical/Types"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
