#include "UI.hpp"

#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/ui/NineSlice.hpp>

#include <cctype>
#include <string>

using namespace geode::prelude;

namespace {
    // True if the game is currently loading its popup square from GDClean
    bool usingGDClean() {
        std::string path = CCFileUtils::get()->fullPathForFilename("GJ_square01.png", false);

        // ignore case and spaces, since the pack's folder can be named a few ways
        std::string simple;
        for (unsigned char c : path) {
            if (c != ' ') simple += static_cast<char>(std::tolower(c));
        }
        return simple.find("gdclean") != std::string::npos
            || simple.find("asky74.clean") != std::string::npos;
    }

    CCNode* buttonBackground() {
        // the game's green button, as seen without a texture pack
        if (!usingGDClean()) return CCSprite::create("GJ_button_01.png");

        // GDClean outlines its buttons in colour, but its version of this popup
        // square has a white outline. Shrink it down to button size, keeping
        // the outline thick enough to see
        auto square = NineSlice::create("GJ_square01.png", {}, { 12.f, 12.f, 12.f, 12.f });
        square->setScaleMultiplier(40.f / 28.f);
        square->setContentSize({ 40.f, 40.f });
        return square;
    }
}

namespace ui {
    CCNode* buttonSprite(char const* iconFile) {
        CCSize const size { 40.f, 40.f };

        auto button = CCNode::create();
        button->setContentSize(size);
        button->setAnchorPoint({ .5f, .5f });

        auto background = buttonBackground();
        background->setAnchorPoint({ .5f, .5f });
        background->setPosition(size / 2);
        button->addChild(background);

        auto icon = CCSprite::create(iconFile);
        icon->setPosition(size / 2);
        button->addChild(icon);

        return button;
    }

    bool isFrontmost(CCNode* layer) {
        auto director = CCDirector::get();
        if (director->getIsTransitioning()) return false;

        auto scene = director->getRunningScene();
        // pages further down the scene stack still exist, but must stay quiet
        if (!scene || layer->getParent() != scene) return false;

        for (auto child : CCArrayExt<CCNode*>(scene->getChildren())) {
            if (typeinfo_cast<FLAlertLayer*>(child) && child->isVisible()) return false;
        }
        return true;
    }

    void listenForSwitchKey(CCNode* layer, std::function<void()> action) {
        layer->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "switch-level"),
            [layer, action](Keybind const&, bool down, bool repeat, double) {
                if (!down || repeat || !isFrontmost(layer)) return;

                // run outside the keyboard event, since the screen is about to change
                queueInMainThread([ref = Ref<CCNode>(layer), action] {
                    if (isFrontmost(ref)) action();
                });
            }
        );
    }
}
