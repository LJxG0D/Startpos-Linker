#include "../Links.hpp"
#include "../Switcher.hpp"
#include "../UI.hpp"

#include <Geode/binding/EditLevelLayer.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/LevelInfoLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>
#include <Geode/ui/Notification.hpp>

using namespace geode::prelude;

// Front page of an online level: button back to your start position copy.
// It only appears when one of your created levels is linked to this level
class $modify(LinkLevelInfoLayer, LevelInfoLayer) {
    struct Fields {
        // the copy whose page opened this one, if the back button leads there
        Ref<GJGameLevel> m_cameFrom;
    };

    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;

        m_fields->m_cameFrom = Switcher::get().pageSource();

        // always listen, so the key can explain why nothing happens
        ui::listenForSwitchKey(this, [this] { this->openCopy(); });

        if (!links::findCopy(level->m_levelID.value())) return true;

        auto menu = this->getChildByID("left-side-menu");
        if (!menu) {
            log::warn("left-side-menu not found, switch button not added");
            return true;
        }

        auto button = CCMenuItemExt::createSpriteExtra(
            ui::buttonSprite("switch-icon.png"_spr),
            [this](auto) { this->openCopy(); }
        );
        button->setID("switch-button"_spr);
        menu->addChild(button);
        menu->updateLayout();

        return true;
    }

    void openCopy() {
        auto director = CCDirector::get();
        if (m_isBusy || director->getIsTransitioning()) return;

        // looked up again in case the copy was deleted in the meantime
        auto copy = links::findCopy(m_level->m_levelID.value());
        if (!copy) {
            Notification::create(
                "No created level is linked to this one", NotificationIcon::Warning
            )->show();
            return;
        }

        // going back to the page we came from avoids stacking up screens
        if (m_fields->m_cameFrom == copy) {
            director->popSceneWithTransition(.5f, kPopTransitionFade);
            return;
        }

        director->replaceScene(
            CCTransitionFade::create(.5f, EditLevelLayer::scene(copy))
        );
    }
};
