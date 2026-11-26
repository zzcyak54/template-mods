#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <cmath>

using namespace geode::prelude;

// Helper function to generate smooth rainbow colors (HSV -> RGB)
ccColor3B getRainbowColor(float speed) {
    auto now = std::chrono::steady_clock::now().time_since_epoch();
    double seconds = std::chrono::duration<double>(now).count();

    float hue = std::fmod(seconds * speed * 120.0, 360.0);
    float c = 1.0f;
    float x = c * (1.0f - std::fabs(std::fmod(hue / 60.0f, 2.0f) - 1.0f));

    float r = 0, g = 0, b = 0;
    if (hue < 60)       { r = c; g = x; b = 0; }
    else if (hue < 120) { r = x; g = c; b = 0; }
    else if (hue < 180) { r = 0; g = c; b = x; }
    else if (hue < 240) { r = 0; g = x; b = c; }
    else if (hue < 300) { r = x; g = 0; b = c; }
    else                { r = c; g = 0; b = x; }

    return {
        static_cast<GLubyte>(r * 255),
        static_cast<GLubyte>(g * 255),
        static_cast<GLubyte>(b * 255)
    };
}

// Hook HardStreak (handles the wave trail rendering in GD)
class $modify(NeonHardStreak, HardStreak) {
    void updateStroke(float dt) {
        auto mod = Mod::get();

        // Keep vanilla behavior if the mod is disabled
        if (!mod->getSettingValue<bool>("enabled")) {
            HardStreak::updateStroke(dt);
            return;
        }

        // Read settings from mod.json
        bool solidTrail = mod->getSettingValue<bool>("solid-trail");
        float trailSize = static_cast<float>(mod->getSettingValue<double>("trail-size"));
        bool rainbowMode = mod->getSettingValue<bool>("rainbow-mode");
        float rainbowSpeed = static_cast<float>(mod->getSettingValue<double>("rainbow-speed"));

        // 1. Disable music pulsing if Solid Trail is enabled
        if (solidTrail) {
            m_isSolid = true;
            m_pulseSize = trailSize;
        }

        // 2. Apply custom trail thickness
        m_strokeWidth = 10.0f * trailSize;

        // 3. Apply smooth rainbow effect if enabled
        if (rainbowMode) {
            this->setColor(getRainbowColor(rainbowSpeed));
        }

        // Call original updateStroke with modified properties
        HardStreak::updateStroke(dt);
    }
};
