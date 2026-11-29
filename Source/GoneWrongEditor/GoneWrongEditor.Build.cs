using UnrealBuildTool;

public class GoneWrongEditor : ModuleRules
{
	public GoneWrongEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"GoneWrong"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"UnrealEd",
			"EditorStyle",
			"EditorWidgets",
			"ToolMenus",
			"Slate",
			"SlateCore"
		});
	}
}
