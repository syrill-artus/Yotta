using UnrealBuildTool;

public class DTFluxUtilities : ModuleRules
{
	public DTFluxUtilities(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core"
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
				"DTFluxCore",
				"DTFluxCoreSubsystem",
				"AvalancheMedia",
			}
		);
	}
}