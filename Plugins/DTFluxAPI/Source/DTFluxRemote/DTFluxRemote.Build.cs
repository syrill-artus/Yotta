using UnrealBuildTool;

public class DTFluxRemote : ModuleRules
{
    public DTFluxRemote(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "CoreUObject",
                "Engine",
                "Slate",
                "SlateCore",
                "HttpServer",
                "JsonUtilities",
                "Json", 
                "DTFluxProjectSettings", 
                "AvalancheMedia"
            }
        );
    }
}