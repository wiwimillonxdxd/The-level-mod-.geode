#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <array>
#include <string>

using namespace geode::prelude;

static std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

static bool isSupported(std::string const& levelName) {
    static const std::array<const char*, 11> names = {
        "slaughterhouse", "bloodbath", "peaceful", "acheron", "limbo",
        "orbit", "submission", "vortex", "grief", "society", "artemis 13"
    };
    auto n = lower(levelName);
    for (auto name : names) {
        if (n.find(name) != std::string::npos) return true;
    }
    return false;
}

class $modify(VLPlayLayer, PlayLayer) {
    struct Fields {
        float elapsed = 0.f;
        bool done = false;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        auto mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) return;
        if (m_fields->done) return;

        bool all = mod->getSettingValue<bool>("all-levels");
        if (!all && !isSupported(m_level->m_levelName)) return;

        m_fields->elapsed += dt;
        float delay = static_cast<float>(mod->getSettingValue<double>("delay"));

        if (m_fields->elapsed >= delay && m_player1 && !m_player1->m_isDead) {
            m_fields->done = true;
            this->levelComplete();
        }
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->elapsed = 0.f;
        m_fields->done = false;
    }
};