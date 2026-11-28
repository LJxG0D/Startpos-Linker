#include "../Links.hpp"
#include "../UI.hpp"
#include "PlayLayer.hpp"

#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/PauseLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

// Pause menu switch button, mainly for devices without a keyboard
class $modify(LinkPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        if (!Mod::get()->getSettingValue<bool>("pause-button")) return;

        auto playLayer = PlayLayer::get();
        if (!playLayer || !playLayer->m_level) return;

        auto level = playLayer->m_level;
        bool canSwitch = links::isCreatedLevel(level)
            ? links::getLinkedID(level) > 0
            : links::findCopy(level->m_levelID.value()) != nullptr;
        if (!canSwitch) return;

        auto menu = this->getChildByID("left-button-menu");
        if (!menu) {
            log::warn("left-button-menu not found, switch button not added");
            return;
        }

        auto sprite = ui::buttonSprite("switch-icon.png"_spr);
        sprite->setScale(.8f);

        auto button = CCMenuItemExt::createSpriteExtra(
            sprite,
            [](auto) {
                queueInMainThread([] { switchPlayingLevel(); });
            }
        );
        button->setID("switch-button"_spr);
        menu->addChild(button);
        menu->updateLayout();
    }
};
