#include "GoneWrongEditor.h"
#include "Greybox/ChicagoGreyboxWorld.h"
#include "ToolMenus.h"
#include "Editor.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "LevelEditor.h"

#define LOCTEXT_NAMESPACE "FGoneWrongEditorModule"

void FGoneWrongEditorModule::StartupModule()
{
	UToolMenus::RegisterStartupCallback(
		FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FGoneWrongEditorModule::RegisterMenus));
}

void FGoneWrongEditorModule::ShutdownModule()
{
	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);
}

void FGoneWrongEditorModule::RegisterMenus()
{
	FToolMenuOwnerScoped OwnerScoped(this);
	UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Tools");
	FToolMenuSection& Section = Menu->FindOrAddSection("GoneWrong");
	Section.AddMenuEntry(
		"BuildChicagoGreybox",
		LOCTEXT("BuildChicagoGreybox", "Gone Wrong: Build Chicago Greybox"),
		LOCTEXT("BuildChicagoGreyboxTooltip",
			"Spawns South Side Foothold + Loop/Medical stubs + corridor for Phase 0."),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateRaw(this, &FGoneWrongEditorModule::BuildChicagoGreybox)));
}

void FGoneWrongEditorModule::BuildChicagoGreybox()
{
	if (!GEditor)
	{
		return;
	}

	UWorld* World = GEditor->GetEditorWorldContext().World();
	if (!World)
	{
		return;
	}

	for (TActorIterator<AChicagoGreyboxWorld> It(World); It; ++It)
	{
		It->RebuildGreybox();
		return;
	}

	FActorSpawnParameters Params;
	Params.Name = TEXT("ChicagoGreyboxWorld");
	AChicagoGreyboxWorld* Greybox = World->SpawnActor<AChicagoGreyboxWorld>(
		AChicagoGreyboxWorld::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
	if (Greybox)
	{
		Greybox->RebuildGreybox();
	}
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FGoneWrongEditorModule, GoneWrongEditor)
