#include "Hooks.h"

namespace
{
	void Load()
	{
		Hooks::Install();
	}
}

SKSEPluginInfo(
	.Version = REL::Version{ Version::MAJOR, Version::MINOR, Version::PATCH },
	.Name = Version::PROJECT,
	.Author = "VanCZ1"sv,
	.SupportEmail = ""sv,
	.StructCompatibility = SKSE::StructCompatibility::Independent,
	.RuntimeCompatibility = SKSE::VersionIndependence::AddressLibrary
)

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse, { .log = true });

	const auto gameVersion = a_skse->RuntimeVersion().string();
	logger::info("Game version: {}", gameVersion);
	Load();

	return true;
}
