#include "../Links.hpp"
#include "../Switcher.hpp"
#include "PlayLayer.hpp"

#include <Geode/binding/EditLevelLayer.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <Geode/binding/LevelInfoLayer.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/ui/Notification.hpp>

using namespace geode::prelude;

class $modify(LinkPlayLayer, PlayLayer) {
    struct Fields {
        // true if this level was started by switching to it
        bool m_switchedInto = false;
    };

// PlayLayer::init takes an extra argument before 2.209
#if GEODE_COMP_GD_VERSION < 22090
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        bool switchedInto = Switcher::get().isSwapTarget(level);

        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
#else
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        bool switchedInto = Switcher::get().isSwapTarget(level);

        if (!PlayLayer::init(level, dontCreateObjects)) return false;
#endif

        m_fields->m_switchedInto = switchedInto;
        if (links::isCreatedLevel(level)) links::markUsed(level);

        // removed automatically together with this PlayLayer
        this->addEventListener(
            KeybindSettingPressedEventV3(Mod::get(), "switch-level"),
            [](Keybind const&, bool down, bool repeat, double) {
                if (down && !repeat) {
                    // run outside the keyboard event, since this layer gets destroyed
                    queueInMainThread([] { switchPlayingLevel(); });
                }
            }
        );

        return true;
    }

    void onQuit() {
        // After switching, the game doesn't know which menu this level belongs
        // to, so send the player to the right front page ourselves
        bool redirect = m_fields->m_switchedInto && !Switcher::get().isSwapping();
        Ref<GJGameLevel> level = m_level;

        PlayLayer::onQuit();

        if (!redirect || !level) return;

        auto scene = links::isCreatedLevel(level)
            ? EditLevelLayer::scene(level)
            : LevelInfoLayer::scene(level, false);

        CCDirector::get()->replaceScene(CCTransitionFade::create(.5f, scene));
    }
};

void switchPlayingLevel() {
    auto playLayer = PlayLayer::get();
    if (!playLayer) return;

    auto level = playLayer->m_level;
    if (!level) return;

    if (links::isCreatedLevel(level)) {
        // start position copy -> real level
        int id = links::getLinkedID(level);
        if (id <= 0) {
            Notification::create(
                "Not linked. Link it from the level's front page", NotificationIcon::Warning
            )->show();
            return;
        }
        links::markUsed(level);
        Switcher::get().playOnline(id);
    }
    else {
        // real level -> start position copy
        auto copy = links::findCopy(level->m_levelID.value());
        if (!copy) {
            Notification::create(
                "No created level is linked to this one", NotificationIcon::Warning
            )->show();
            return;
        }
        Switcher::get().swapGameplay(copy);
    }
}
