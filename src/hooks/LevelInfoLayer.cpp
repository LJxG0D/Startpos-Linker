#include "../Links.hpp"

#include <Geode/binding/EditLevelLayer.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/LevelInfoLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/ui/Notification.hpp>

using namespace geode::prelude;

// Front page of an online level: button back to your start position copy.
// It only appears when one of your created levels is linked to this level
class $modify(LinkLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        if (!links::findCopy(level->m_levelID.value())) return true;

        auto menu = this->getChildByID("left-side-menu");
        if (!menu) {
            log::warn("left-side-menu not found, switch button not added");
            return true;
        }

        auto button = CCMenuItemExt::createSpriteExtraWithFilename(
            "switch-button.png"_spr, 1.f,
            [this](auto) { this->openCopy(); }
        );
        button->setID("switch-button"_spr);
        menu->addChild(button);
        menu->updateLayout();

        return true;
    }

    void openCopy() {
        if (m_isBusy || CCDirector::get()->getIsTransitioning()) return;

        // looked up again in case the copy was deleted in the meantime
        auto copy = links::findCopy(m_level->m_levelID.value());
        if (!copy) {
            Notification::create("The linked copy no longer exists", NotificationIcon::Error)->show();
            return;
        }

        CCDirector::get()->replaceScene(
            CCTransitionFade::create(.5f, EditLevelLayer::scene(copy))
        );
    }
};
