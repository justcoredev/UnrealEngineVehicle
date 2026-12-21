using UnrealBuildTool;

public class CustomVehicle : ModuleRules
{
    public CustomVehicle(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "ChaosVehicles"
        });
    }
}
