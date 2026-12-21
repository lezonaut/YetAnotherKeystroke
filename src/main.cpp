#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

static CCLabelBMFont* g_p1Label = nullptr;
static CCLabelBMFont* g_p2Label = nullptr;

static unsigned int g_p1Clicks = 0;
static unsigned int g_p2Clicks = 0;

static bool g_p1Pressed = false;
static bool g_p2Pressed = false;

static void refreshHUD() {
    if (g_p1Label) {
        std::string text = "P1  " + std::to_string(g_p1Clicks);
        g_p1Label->setString(text.c_str());

        g_p1Label->setColor(
            g_p1Pressed
                ? ccColor3B{90, 220, 150}
                : ccColor3B{165, 170, 180}
        );
    }

    if (g_p2Label) {
        std::string text = "P2  " + std::to_string(g_p2Clicks);
        g_p2Label->setString(text.c_str());

        g_p2Label->setColor(
            g_p2Pressed
                ? ccColor3B{90, 220, 150}
                : ccColor3B{165, 170, 180}
        );
    }
}

static void registerInput(PlayerObject* player, bool down) {
    auto play = PlayLayer::get();
    if (!play || !player) return;

    if (player == play->m_player1) {
        if (down && !g_p1Pressed) {
            ++g_p1Clicks;
        }

        g_p1Pressed = down;
    }
    else if (player == play->m_player2) {
        if (down && !g_p2Pressed) {
            ++g_p2Clicks;
        }

        g_p2Pressed = down;
    }

    refreshHUD();
}

class $modify(YAKPlayer, PlayerObject) {
    bool pushButton(PlayerButton button) {
        bool result = PlayerObject::pushButton(button);

        registerInput(this, true);

        return result;
    }

    bool releaseButton(PlayerButton button) {
        bool result = PlayerObject::releaseButton(button);

        registerInput(this, false);

        return result;
    }
};

class $modify(YAKPlayLayer, PlayLayer) {
    bool init(
        GJGameLevel* level,
        bool useReplay,
        bool dontCreateObjects
    ) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) {
            return false;
        }

        g_p1Clicks = 0;
        g_p2Clicks = 0;
        g_p1Pressed = false;
        g_p2Pressed = false;

        auto size = CCDirector::sharedDirector()->getWinSize();

        g_p1Label = CCLabelBMFont::create(
            "P1  0",
            "bigFont.fnt"
        );

        g_p2Label = CCLabelBMFont::create(
            "P2  0",
            "bigFont.fnt"
        );

        if (g_p1Label) {
            g_p1Label->setAnchorPoint({1.f, 1.f});
            g_p1Label->setScale(0.45f);
            g_p1Label->setPosition({
                size.width - 20.f,
                size.height - 25.f
            });

            g_p1Label->setColor({165, 170, 180});
            this->addChild(g_p1Label, 9999);
        }

        if (g_p2Label) {
            g_p2Label->setAnchorPoint({1.f, 1.f});
            g_p2Label->setScale(0.45f);
            g_p2Label->setPosition({
                size.width - 20.f,
                size.height - 55.f
            });

            g_p2Label->setColor({165, 170, 180});
            this->addChild(g_p2Label, 9999);
        }

        log::info("YetAnotherKeystroke HUD initialized.");

        return true;
    }

    void onQuit() {
        g_p1Label = nullptr;
        g_p2Label = nullptr;

        g_p1Clicks = 0;
        g_p2Clicks = 0;
        g_p1Pressed = false;
        g_p2Pressed = false;

        PlayLayer::onQuit();
    }
};
