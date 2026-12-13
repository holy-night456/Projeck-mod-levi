#pragma once

#include <string>
#include <string_view>

#include <pl/Config.hpp>

namespace clange_me {

struct ModConfig {
    int version = 1;
    bool enabled = true;
    bool unlockRenderDistance = true;
    int horizonChunks = 32;
    bool clearHorizonFog = true;
    float fogDistanceMultiplier = 2.5f;
    bool performanceGuard = true;
};

nlohmann::json makeDefaultConfigJson();
nlohmann::json makeConfigSchemaJson();

} // namespace clange_me

template <> struct pl::config::Schema<clange_me::ModConfig> {
    static constexpr std::string_view title = "HorizonForge Settings";
    static constexpr std::string_view description = "Pengaturan Cakrawala & Jarak Pandang Jauh";

    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version")
            return {.title = "Config Version", .readOnly = true};
        if (name == "enabled")
            return {.title = "Aktifkan HorizonForge", .description = "Menyalakan atau mematikan mesin cakrawala."};
        if (name == "unlockRenderDistance")
            return {.title = "Unlock Batas Render", .description = "Menembus batas maksimal slider Render Distance HP."};
        if (name == "horizonChunks")
            return {.title = "Target Jarak Cakrawala (Chunks)", .description = "Jarak pandang target (16 - 96 chunks)."};
        if (name == "clearHorizonFog")
            return {.title = "Hapus Kabut Cakrawala", .description = "Menghilangkan kabut tebal agar gunung jauh terlihat."};
        if (name == "fogDistanceMultiplier")
            return {.title = "Pengali Jarak Kabut", .description = "Seberapa jauh kabut didorong mundur (1.0 - 5.0)."};
        if (name == "performanceGuard")
            return {.title = "Mode Hemat RAM (Guard)", .description = "Menjaga stabilitas FPS saat merender jarak jauh."};
        return {};
    }
};
