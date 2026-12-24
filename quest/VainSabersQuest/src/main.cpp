#include "main.hpp"

#include "bsml/shared/BSML.hpp"
#include "config.hpp"
#include "hooks.hpp"
#include "settings.hpp"
#include "beatsaber-hook/shared/utils/il2cpp-functions.hpp"

static modloader::ModInfo modInfo{MOD_ID, VERSION, 0};

extern "C" void setup(CModInfo* info) noexcept {
  *info = modInfo.to_c();
  getConfig().Init(modInfo);
  Paper::Logger::RegisterFileContextId(logger.tag);
  logger.info("VainSabers setup complete");
}

extern "C" void late_load() noexcept {
  il2cpp_functions::Init();
  BSML::Init();
  RegisterVainSabersSettings();
  InstallVainSabersHooks();
  logger.info("VainSabers loaded");
}
