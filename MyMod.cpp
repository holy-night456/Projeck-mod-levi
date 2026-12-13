#include "mod/MyMod.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>

#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace clange_me {

ClangeMeMod &ClangeMeMod::instance() {
    static ClangeMeMod instance;
    return instance;
}

ClangeMeMod::ClangeMeMod() : mSelf(*ll::mod::NativeMod::current()) {}

void ClangeMeMod::scanEngineMemory() {
    std::ifstream maps("/proc/self/maps");
    std::string line;
    uintptr_t minAddr = 0;
    uintptr_t maxAddr = 0;
    bool found = false;

    while (std::getline(maps, line)) {
        if (line.find("libminecraftpe.so") != std::string::npos) {
            uintptr_t start = 0, end = 0;
            if (std::sscanf(line.c_str(), "%lx-%lx", &start, &end) == 2) {
                if (!found || start < minAddr) minAddr = start;
                if (end > maxAddr) maxAddr = end;
                found = true;
            }
        }
    }

    if (found && maxAddr > minAddr) {
        mEngineBaseAddress = minAddr;
        mEngineModuleSize = static_cast<size_t>(maxAddr - minAddr);
        char buf[128];
        std::snprintf(buf, sizeof(buf), "Terhubung (Base: 0x%lx | %.1f MB)",
                      static_cast<unsigned long>(mEngineBaseAddress),
                      static_cast<double>(mEngineModuleSize) / (1024.0 * 1024.0));
        mEngineStatus = buf;
    } else {
        mEngineStatus = "libminecraftpe.so belum terpetakan";
    }
}

void ClangeMeMod::applyHorizonParameters() {
    auto &self = getSelf();
    mConfig.horizonChunks = std::clamp(mConfig.horizonChunks, 8, 128);
    mConfig.fogDistanceMultiplier = std::clamp(mConfig.fogDistanceMultiplier, 1.0f, 10.0f);

    if (mConfigFile.has_value()) {
        mConfigFile->value() = mConfig;
        mConfigFile->save();
    }

    self.getLogger().info(
        "[HorizonForge] Parameter diterapkan -> Target: {} chunks | ClearFog: {} | FogMult: {:.1f}x | Guard: {}",
        mConfig.horizonChunks,
        mConfig.clearHorizonFog ? "ON" : "ON",
        mConfig.fogDistanceMultiplier,
        mConfig.performanceGuard ? "ON" : "OFF"
    );
}

void ClangeMeMod::registerHorizonMenu() {
    pl::ModMenu::registerMenu("HorizonForge", [this]() {
        pl::ModMenu::text("=== HorizonForge Engine v0.1.0 ===");
        pl::ModMenu::text("Status Engine: " + mEngineStatus);

        bool changed = false;

        if (pl::ModMenu::toggle("Aktifkan Mod", &mConfig.enabled)) {
            changed = true;
        }

        if (pl::ModMenu::toggle("Unlock Render Distance", &mConfig.unlockRenderDistance)) {
            changed = true;
        }

        if (pl::ModMenu::sliderInt("Jarak Cakrawala (Chunks)", &mConfig.horizonChunks, 12, 96)) {
            changed = true;
        }

        if (pl::ModMenu::toggle("Dorong / Hapus Kabut Jauh", &mConfig.clearHorizonFog)) {
            changed = true;
        }

        if (pl::ModMenu::sliderFloat("Pengali Jarak Kabut", &mConfig.fogDistanceMultiplier, 1.0f, 6.0f)) {
            changed = true;
        }

        if (pl::ModMenu::toggle("Performance & RAM Guard", &mConfig.performanceGuard)) {
            changed = true;
        }

        if (pl::ModMenu::button("Pindai Ulang Engine & Terapkan")) {
            scanEngineMemory();
            changed = true;
        }

        if (changed) {
            applyHorizonParameters();
        }
    });
}

bool ClangeMeMod::load() {
    auto &self = getSelf();
    self.getLogger().info("Memuat HorizonForge v0.1.0...");

    std::error_code ec;
    std::filesystem::create_directories(self.getDataDir(), ec);
    std::filesystem::create_directories(self.getConfigDir(), ec);

    mConfigFile.emplace();
    if (!mConfigFile->load()) {
        self.getLogger().warn("Membuat config default baru untuk HorizonForge.");
    }
    mConfig = mConfigFile->value();

    scanEngineMemory();
    registerHorizonMenu();

    self.getLogger().info("HorizonForge berhasil dimuat! {}", mEngineStatus);
    return true;
}

bool ClangeMeMod::enable() {
    auto &self = getSelf();
    if (!mConfig.enabled) {
        self.getLogger().info("HorizonForge sedang dinonaktifkan lewat config.");
        return true;
    }

    scanEngineMemory();
    applyHorizonParameters();
    self.getLogger().info("HorizonForge AKTIF!");
    return true;
}

bool ClangeMeMod::disable() {
    getSelf().getLogger().info("HorizonForge dinonaktifkan.");
    return true;
}

bool ClangeMeMod::unload() {
    mConfigFile.reset();
    return true;
}

} // namespace clange_me
