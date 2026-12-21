#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <array>
#include <unordered_set>
#include <string>

using namespace geode::prelude;

struct KeyWidget {
    const char* name;
    CCLayerColor* panel = nullptr;
    CCLabelBMFont* label = nullptr;
    std::unordered_set<int> held;
    unsigned int clicks = 0;
};

static std::array<KeyWidget, 8> g_keys{{
    {"SHIFT"},
    {"CTRL"},
    {"W"},
    {"A"},
    {"S"},
    {"D"},
    {"SPACE"},
    {"UP"}
}};

static bool g_hudReady = false;

static int getKeyIndex(enumKeyCodes key) {
    switch (key) {
        case KEY_Shift:   return 0;
        case KEY_Control: return 1;
        case KEY_W:       return 2;
        case KEY_A:       return 3;
        case KEY_S:       return 4;
        case KEY_D:       return 5;
        case KEY_Space:   return 6;
        case KEY_Up:      return 7;
        default:          return -1;
    }
}

static void refreshKey(int index) {
    if (index < 0 || index >= static_cast<int>(g_keys.size()))
        return;

    auto& key = g_keys[index];
    bool active = !key.held.empty();

    if (key.label) {
        std::string text =
            std::string(key.name) + "  " +
            std::to_string(key.clicks);

        key.label->setString(text.c_str());
        key.label->setColor(
            active
                ? ccColor3B{90, 220, 150}
                : ccColor3B{190, 195, 205}
        );
    }

    if (key.panel) {
        key.panel->setColor(
            active
                ? ccColor3B{30, 65, 48}
                : ccColor3B{30, 33, 40}
        );
    }
}

static void resetKeys() {
    for (auto& key : g_keys) {
        key.panel = nullptr;
        key.label = nullptr;
        key.held.clear();
        key.clicks = 0;
    }

    g_hudReady = false;
}

static void registerKey(enumKeyCodes keyCode, bool down, bool repeat) {
    if (!PlayLayer::get() || !g_hudReady)
        return;

    int index = getKeyIndex(keyCode);

    if (index < 0)
        return;

    auto& key = g_keys[index];
    int code = static_cast<int>(keyCode);

    if (down) {
        auto result = key.held.insert(code);

        if (result.second && !repeat)
            ++key.clicks;
    }
    else {
        key.held.erase(code);
    }

    refreshKey(index);
}

class $modify(YAKKeyboardDispatcher, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(
        enumKeyCodes key,
        bool down,
        bool repeat,
        double timestamp
    ) {
        bool result = CCKeyboardDispatcher::dispatchKeyboardMSG(
            key,
            down,
            repeat,
            timestamp
        );

        registerKey(key, down, repeat);

        return result;
    }
};

class $modify(YAKPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects))
            return false;

        resetKeys();

        auto size = CCDirector::sharedDirector()->getWinSize();

        // HUD anchor: upper-left area.
        const float startX = 14.f;
        const float startY = size.height - 48.f;

        // SHIFT above W; CTRL/A/S/D; SPACE and UP below.
        const std::array<CCPoint, 8> positions{{
            {startX,        startY},
            {startX,        startY - 36.f},
            {startX + 48.f, startY},
            {startX + 48.f, startY - 36.f},
            {startX + 96.f, startY - 36.f},
            {startX + 144.f, startY - 36.f},
            {startX + 48.f, startY - 72.f},
            {startX + 104.f, startY - 72.f}
        }};

        for (int i = 0; i < static_cast<int>(g_keys.size()); ++i) {
            auto& key = g_keys[i];

            key.panel = CCLayerColor::create(
                {30, 33, 40, 220},
                46.f,
                28.f
            );

            if (!key.panel)
                continue;

            key.panel->setAnchorPoint({0.f, 0.f});
            key.panel->setPosition(positions[i]);
            this->addChild(key.panel, 9999);

            key.label = CCLabelBMFont::create(
                key.name,
                "bigFont.fnt"
            );

            if (key.label) {
                key.label->setAnchorPoint({0.5f, 0.5f});
                key.label->setPosition({23.f, 14.f});
                key.label->setScale(0.32f);
                key.label->setColor({190, 195, 205});
                key.panel->addChild(key.label);
            }
        }

        g_hudReady = true;

        log::info("YetAnotherKeystroke v2 stage 1 initialized.");

        return true;
    }

    void onQuit() {
        resetKeys();
        PlayLayer::onQuit();
    }
};
