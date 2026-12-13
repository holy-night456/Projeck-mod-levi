#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "mod/Config.h"

#include <pl/Mod.hpp>

namespace clange_me {

class ClangeMeMod {
  public:
    static ClangeMeMod &instance();

    ClangeMeMod();

    [[nodiscard]] ll::mod::NativeMod &getSelf() const { return mSelf; }

    bool load();
    bool enable();
    bool disable();
    bool unload();

  private:
    void registerHorizonMenu();
    void scanEngineMemory();
    void applyHorizonParameters();

    ll::mod::NativeMod &mSelf;
    ModConfig mConfig;
    std::optional<pl::config::ConfigFile<ModConfig>> mConfigFile;

    uintptr_t mEngineBaseAddress = 0;
    size_t mEngineModuleSize = 0;
    std::string mEngineStatus = "Menunggu inisialisasi...";
};

} // namespace clange_me
