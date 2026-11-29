#include "UI.hpp"

#include <Geode/binding/FLAlertLayer.hpp>
#include <Geode/loader/SettingV3.hpp>

using namespace geode::prelude;

namespace ui {
    CCSprite* buttonSprite(char const* iconFile) {
        // dark square with a white outline, to match clean texture packs
        auto background = CCSprite::create("button-bg.png"_spr);

        auto icon = CCSprite::create(iconFile);
        icon->setPosition(background->getContentSize() / 2);
        background->addChild(icon);

        return background;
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
