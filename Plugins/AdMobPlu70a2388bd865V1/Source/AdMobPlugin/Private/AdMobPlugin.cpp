// Copyright Belaref Said, 2025. All Rights Reserved.

#include "AdMobPlugin.h"

#define LOCTEXT_NAMESPACE "FAdMobPluginModule"

void FAdMobPluginModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	UE_LOG(LogTemp, Log, TEXT("AdMobPlugin: Module Started"));
}

void FAdMobPluginModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module. For modules that support dynamic reloading,
	// we call this function before unloading the module.
	UE_LOG(LogTemp, Log, TEXT("AdMobPlugin: Module Shutdown"));
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FAdMobPluginModule, AdMobPlugin)
