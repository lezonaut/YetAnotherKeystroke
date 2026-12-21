#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <unordered_map>
#include <unordered_set>
#include <string>

using namespace geode::prelude;

// HUD labels
static CCLabelBMFont* g_p1Label = nullptr;
static CCLabelBMFont* g_p2Label = nullptr;

// HUD backgrounds
static CCLayerColor* g_p1Panel = nullptr;
static CCLayerColor* g_p2Panel = nullptr;

// Click counters
static unsigned int g_p1Clicks = 0;
static unsigned int g_p2Clicks = 0;

// Track held buttons independently for each player
static std::unordered_map<
    PlayerObject*,
    std::unordered_set<int>
> g_heldButtons;

// Refresh HUD
static void refreshHUD() {
    auto play = PlayLayer::get();

    if (!play) return;

    bool p1Pressed = false;
    bool p2Pressed = false;

    if (play->m_player1) {
        p1Pressed = !g_heldButtons[play->m_player1].empty();
    }

    if (play->m_player2) {
        p2Pressed = !g_heldButtons[play->m_player2].empty();
    }

    // P1
    if (g_p1Label) {
        std::string text =
            "P1  " + std::to_string(g_p1Clicks);

        g_p1Label->setString(text.c_str());

        g_p1Label->setColor(
            p1Pressed
                ? ccColor3B{90, 220, 150}
                : ccColor3B{175, 180, 190}
        );
    }

    if (g_p1Panel) {
        g_p1Panel->setColor(
            p1Pressed
                ? ccColor3B{30, 65, 48}
                : ccColor3B{30, 33, 40}
        );
    }

    // P2
    if (g_p2Label) {
        std::string text =
            "P2  " + std::to_string(g_p2Clicks);

        g_p2Label->setString(text.c_str());

        g_p2Label->setColor(
            p2Pressed
                ? ccColor3B{90, 220, 150}
                : ccColor3B{175, 180, 190}
        );
    }

    if (g_p2Panel) {
        g_p2Panel->setColor(
            p2Pressed
                ? ccColor3B{30, 65, 48}
                : ccColor3B{30, 33, 40}
        );
    }
}

// Register gameplay input
static void registerInput(
    PlayerObject* player,
    PlayerButton button,
    bool down
) {
    auto play = PlayLayer::get();

    if (!play || !player) return;

    bool isP1 = player == play->m_player1;
    bool isP2 = player == play->m_player2;

    if (!isP1 && !isP2) return;

    int buttonID = static_cast<int>(button);

    auto& held = g_heldButtons[player];

    if (down) {
        // Count only a new press, not a repeated press.
        auto result = held.insert(buttonID);

        if (result.second) {
            if (isP1) {
                ++g_p1Clicks;
            }
            else if (isP2) {
                ++g_p2Clicks;
            }
        }
    }
    else {
        held.erase(buttonID);
    }

    refreshHUD();
}

// PlayerObject hooks
class $modify(YAKPlayer, PlayerObject) {

    bool pushButton(PlayerButton button) {
        bool result =
            PlayerObject::pushButton(button);

        registerInput(this, button, true);

        return result;
    }

    bool releaseButton(PlayerButton button) {
        bool result =
            PlayerObject::releaseButton(button);

        registerInput(this, button, false);

        return result;
    }
};

// PlayLayer hooks
class $modify(YAKPlayLayer, PlayLayer) {

    bool init(
        GJGameLevel* level,
        bool useReplay,
        bool dontCreateObjects
    ) {
        if (!PlayLayer::init(
            level,
            useReplay,
            dontCreateObjects
        )) {
            return false;
        }

        // Reset statistics
        g_p1Clicks = 0;
        g_p2Clicks = 0;
        g_heldButtons.clear();

        // Reset HUD pointers
        g_p1Label = nullptr;
        g_p2Label = nullptr;
        g_p1Panel = nullptr;
        g_p2Panel = nullptr;

        auto size =
            CCDirector::sharedDirector()->getWinSize();

        // P1 background
        g_p1Panel = CCLayerColor::create(
            {30, 33, 40, 210},
            100.f,
            28.f
        );

        if (g_p1Panel) {
            g_p1Panel->setAnchorPoint({0.f, 0.f});

            g_p1Panel->setPosition({
                size.width - 115.f,
                size.height - 43.f
            });

            this->addChild(g_p1Panel, 9999);

            // P1 text
            g_p1Label = CCLabelBMFont::create(
                "P1  0",
                "bigFont.fnt"
            );

            if (g_p1Label) {
                g_p1Label->setAnchorPoint({0.f, 0.5f});
                g_p1Label->setPosition({9.f, 14.f});
                g_p1Label->setScale(0.42f);
                g_p1Label->setColor({175, 180, 190});

                g_p1Panel->addChild(g_p1Label);
            }
        }

        // P2 background
        g_p2Panel = CCLayerColor::create(
            {30, 33, 40, 210},
            100.f,
            28.f
        );

        if (g_p2Panel) {
            g_p2Panel->setAnchorPoint({0.f, 0.f});

            g_p2Panel->setPosition({
                size.width - 115.f,
                size.height - 76.f
            });

            this->addChild(g_p2Panel, 9999);

            // P2 text
            g_p2Label = CCLabelBMFont::create(
                "P2  0",
                "bigFont.fnt"
            );

            if (g_p2Label) {
                g_p2Label->setAnchorPoint({0.f, 0.5f});
                g_p2Label->setPosition({9.f, 14.f});
                g_p2Label->setScale(0.42f);
                g_p2Label->setColor({175, 180, 190});

                g_p2Panel->addChild(g_p2Label);
            }
        }

        log::info(
            "YetAnotherKeystroke initialized."
        );

        return true;
    }

    void onQuit() {
        // Clear pointers before the layer is destroyed
        g_p1Label = nullptr;
        g_p2Label = nullptr;

        g_p1Panel = nullptr;
        g_p2Panel = nullptr;

        g_p1Clicks = 0;
        g_p2Clicks = 0;

        g_heldButtons.clear();

        PlayLayer::onQuit();
    }
};
