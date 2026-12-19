using UnrealBuildTool;

public class RoadsOfJade : ModuleRules
{
    public RoadsOfJade(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        // The files use the same short names in their anonymous namespaces; merged into one unit they would collide.
        bUseUnity = false;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine" });
        PrivateDependencyModuleNames.AddRange(new[] { "InputCore", "Json", "Slate", "SlateCore" });
    }
}
