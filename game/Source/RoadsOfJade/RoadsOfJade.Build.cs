using UnrealBuildTool;

public class RoadsOfJade : ModuleRules
{
    public RoadsOfJade(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        // The files use the same short names in their anonymous namespaces; merged into one unit they would collide.
        bUseUnity = false;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine" });
        // GeometryCore and GeometryFramework carry the ground of the walk probe: a mesh built at run time that collides.
        PrivateDependencyModuleNames.AddRange(new[] { "GeometryCore", "GeometryFramework", "InputCore", "Json", "Slate", "SlateCore" });
    }
}
